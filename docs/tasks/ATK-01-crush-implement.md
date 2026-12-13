# TASK ATK-01：Crush（破防重击）实施

- 执行者：DeepSeek（按本文逐条连线）+ Claude 复核
- 前置：`Montage_E_G_Crush` 已在编辑器中完成；**需 UE 编辑器运行 + unreal-mcp 在线**
- 接口计数：不变（150）——本任务不新增任何接口、不改分发器
- 设计依据：`docs/16-atk-expand-design.md` 第 1.1 节与第 2 节

## 目标

在现有三招之外新增第 4 招 `Crush`（破防重击）：玩家**格挡中**且距离 ≤200 时，敌人优先选此招；高削轫一击打穿格挡（`BreakPoise` → `GuardBreak`，约 1.1s 惩罚）。玩家格挡之外的行为一律不受影响。

## 已核实的现状（可直接使用）

- 选招架构：`BTS_UpdateAIState` 只发 `AI_SetState(Attack)`；**具体招式选择在 `BT_EnemyBase` Selector 分支 + `BTT_EnemyAttack`**（Common 族传空 RowName 时随机；`AttackByType(E_AttackType, FName)` 按行名播放）。
- **本任务不改 `BTS_UpdateAIState`、不加黑板键**（拍板结论）：「玩家是否格挡」这类单状态判断收进一个自定义装饰器 `BTD_TargetGuarding`，由 BT 分支直接消费。理由：① 黑板只存需要跨节点/跨帧共享的数据，单点判断不该污染黑板；② BTS 资产已庞大，避免在 EXEC-01 链路上再加改动的风险；③ 权限表本来就允许 BTD 读黑板 + 走接口查询（BTD 只读，不写任何东西）。
- `Enemy/AI/` 下现有目录：`BehaviourTree` / `Service` / `Task`，**没有自定义 BTD** → 需新建 `Enemy/AI/Decorator/`。
- `BTS_UpdateAIState` ⑤ 已有玩家 Exec 检查链路（EXEC-01，保持原样）：
  `TargetActor` 实现 `BPI_Player` → `GetActionStateComponent` → Cast To `BPI_ActionState` → `GetActionState()` == `Exec` → 跳过 Attack。
- 攻击执行层 `BPC_AttackTrace` 无需改动：`ANS_Enemy_AttackWindow → OnAttackWindow` 开关窗口、蒙太奇 `On Completed` 还令牌 + `AI_ReturnToInitialState` 均为通用机制。
- 命中分流已有：`ReceiveDamage` 返回 `Blocked` → BlockSpark、`BreakPoise` → 破防反馈（`PlayHitFeedback`），无需新代码。
- `ST_AttackData` 已有 `PoiseDdamageRate`（削轫倍率）字段，够用，**不改结构体**（拍板选项 2 选 A）。

## 操作清单

### A. 蒙太奇通知（编辑器内）

打开 `Content/Enemy/Animation/Montage/Crush/Montage_E_G_Crush`，确认/补齐：

| 项 | 要求 |
| --- | --- |
| Slot | 照抄 `Montage_E_G_Common_1` 的 Slot 与 Blend 设置 |
| `ANS_AttackWarning` | 前摇开始时放置（或前摇 30% 处），持续到**攻击判定帧之前**结束；总预警时长 ≥0.5s |
| `ANS_Enemy_AttackWindow` | 在挥击命中帧 Begin，约 0.1~0.15s 后 End（窗口=判定帧） |
| 段/Section | 单段，不需要 SectionStart；`Next` 留空 |

> 若动画前摇本身足够长（0.75~0.9s），Warning 从起始帧放即可。

### B. 枚举（`Code/Enum/E_AttackType`）

追加末尾：`Crush`（现顺序 Common → Sweep → Lunge → **Crush**）。禁止插中间。

### C. `DT_EnemyAttacks` 新增行 `Crush`

| 列 | 值 | 说明 |
| --- | --- | --- |
| ID | `Crush` | 与行名一致 |
| AttackType | `Crush` | |
| Montage | `Montage_E_G_Crush` | |
| Next / SectionStart | 空 / 空 | |
| CancelStart | 0 | 敌人不走取消窗口 |
| DamageRate | 0.85（0.8~0.9） | 直伤压低，破防才是重点 |
| PoiseDdamageRate | **2.2（2.0~2.5）** | 核心数值；调参以「玩家 1~2 次格挡内 Poise 归零」为准 |
| HitStop | 0.09（0.08~0.1） | |
| LaunchEnemy | (0, -150, 0) 量级 | 破防后推出贴身距离 |
| LaunchSelf / MotionSelf | 0 / 0 | |
| MoveSpeed | 默认 600 | ＜610 无代码位移 → 原地 |
| 其余（CanUseInAir、PlayGravity、MoveFriction、bLockPelvisZ） | 默认 | 照抄 Sweep 行 |

### D. 新建装饰器 `BTD_TargetGuarding`（只读查询，不写任何状态）

新建目录 `Content/Enemy/AI/Decorator/`，创建蓝图 `BTD_TargetGuarding`（父类 `BTDecorator_BlueprintBase`）。

```
事件：PerformConditionCheckAI（Owner Controller / Controlled Pawn）
  ├─ Owner Controller → Get Blackboard → Get Value as Object "TargetActor"（只读黑板，权限表允许）
  ├─ TargetActor 无效 → return false
  ├─ TargetActor 实现 BPI_Player？
  │     ├─ 否 → return false
  │     └─ 是 →【接口】GetActionStateComponent
  │             → Cast To BPI_ActionState（Cast 目标一律是接口）
  │             →【接口】GetActionState()
  │             → == Guard ? return true : return false
  └─ 全程只读：不写黑板、不改 AI 状态、不动任何组件变量
```

要点：

- 判定只有一处（本装饰器），别在别处再写一份「玩家是否格挡」。
- 视作纯条件：类默认值 / 实例上 **Observer Aborts = None**（不要因为格挡状态变化打断别的分支运行）。
- 该事件会在分支被评估时按帧执行，每次成本 = 一次接口消息链，可接受；不做节流。
- 命名对齐现有 `BTS_` / `BTT_` 前缀习惯（`BTD_`）。

### E. `BT_EnemyBase` Selector 新增 Crush 分支（依赖 D 完成）

分支顺序（攻击段）：

```
… 受控/死亡分支（不动）
【新增】Crush 分支
    BTD：[D] BTD_TargetGuarding（自定义，见上）
    BTD：Distance ≤ 200（照抄 Sweep 分支的距离条件写法，只改阈值）
    BTD：Cooldown 6s（BT 内建 Cooldown 装饰器）
    └─ BTT_EnemyAttack(RowName = "Crush")
Sweep 分支（≤125，不动）
Common 分支（125~350，不动）
```

要点：

- Crush 分支必须排在 Sweep/Common **之前**（格挡中的玩家贴身也吃破防招）。
- BTT_EnemyAttack 传**确切行名** `Crush`（不传空——空 RowName 是 Common 族随机口径）。
- 令牌 / Attack CD / Exec 闸门全部复用 BTS 既有逻辑，不在 BT 里重复；**BTS 保持零改动**。

## 红线汇总（按修正后方案）

```
✗ 不新增接口 / 不改分发器 / 接口数保持 150
✗ 不动 BPC_AttackTrace、BPC_AI 内部逻辑
✗ 不改 ST_AttackData 结构体、不改玩家资产
✗ 不动 BTS_UpdateAIState；不加黑板键（TargetGuarding 不进黑板，由 BTD 直接读）
✗ 枚举只追加末尾
✗ 不在组件里 SetTimer 做招式冷却（用 BT Cooldown 装饰器）
✗ 新资产仅：代码文件夹下的一个蓝图 BTD_TargetGuarding + DT_EnemyAttacks 一行 + E_AttackType 末尾值
```

## 实施顺序（修正后）

```
① Montage_E_G_Crush 通知（已完成）
② E_AttackType 追加 Crush（已完成）
③ DT_EnemyAttacks 新增 Crush 行（已完成）
④ 新建 BTD_TargetGuarding（Content/Enemy/AI/Decorator/）
⑤ BT_EnemyBase Selector 插入 Crush 分支（BTD_TargetGuarding + 距离 ≤200 + Cooldown 6s + RowName="Crush"）
```

## 验收标准（PIE，开 bShowAttackTraceDebug）

| # | 场景 | 预期 |
| --- | --- | --- |
| 1 | 玩家正面举盾不动，距离 ≤200 | 冷却好后出 Crush；1~2 次格挡内 Poise 归零 → GuardBreak → 约 1.1s 惩罚 |
| 2 | 玩家在预警内**完美格挡** Crush | 免伤 + 清格挡 CD + 反击窗口照旧，不破韧 |
| 3 | 玩家举盾但距离 250~350 | 不出 Crush，出 Common 族（行为同现状） |
| 4 | 玩家不举盾（任何距离） | **永远不会**出 Crush |
| 5 | 玩家 Exec 中 | 仍不出任何招（EXEC-01 不回归） |
| 6 | 令牌名额已满 | 不进 Attack，无异常 |
| 7 | Crush 前摇被打断（玩家抢先命中） | 敌人正常 HitLight 打断（现状语义，无霸体） |
| 8 | 冷却 | 6s 内不重复出 Crush |
| 9 | Crush 全流程结束 | 先还令牌再回 Chase/Idle（既有顺序不变），无残留状态 |

## 回报格式

按 `docs/tasks/README.md` 通用格式回报；另附：`PoiseDdamageRate` 实测值（几次格挡破韧）、Crush 实际前摇秒数、遇到的「需在编辑器核对」项结论。
