# TASK SYNC-ATK-01：Crush（破防重击）文档同步

- 执行者：DeepSeek（机械同步，只改 Markdown）
- 前置：README 历史行已由 Claude 审核会话补（2026.12.13 · ATK-01）；若 README 未改，**先停并回报**，不要代改 README
- 接口计数：不变（150）——同步时发现任何接口数不一致，停止并回报
- git：**不执行 git commit / push**（由用户授权后的 Claude 审核会话提交）

## 目标

把已落地的「Crush 破防重击」同步进 docs 子文档与任务索引，保证文档 = 编辑器现状。

## 一、事实清单（唯一真相，照此写，不要自行发挥）

### 新资产 / 改动

| 资产 | 变化 |
| --- | --- |
| `Content/Enemy/Animation/Montage/Crush/Montage_E_G_Crush` | 新建；单段；挂 `ANS_AttackWarning`（前摇预警）+ `ANS_Enemy_AttackWindow`（判定帧窗口）|
| `Code/Enum/E_AttackType` | 末尾追加 `Crush` → 现有 4 值：`Common` / `Sweep` / `Lunge` / `Crush` |
| `DT_EnemyAttacks` | 新增行 `Crush`（AttackType=Crush；DamageRate≈0.85；PoiseDdamageRate 2.0~2.5；HitStop≈0.09；LaunchEnemy 小后退；原地无位移）|
| `Content/Enemy/AI/Decorator/BTD_TargetGuarding` | 新建目录 + 蓝图（父类 `BTDecorator_BlueprintBase`）；`PerformConditionCheckAI` 只读查询：读黑板 `TargetActor` → 实现 `BPI_Player` → `GetActionStateComponent` → Cast To `BPI_ActionState` → `GetActionState() == Guard`；Observer Aborts = None |
| `BT_EnemyBase`（Selector） | Sweep 分支**之前**新增 Crush 分支：`BTD_TargetGuarding` + 距离 ≤200 + Cooldown 6s → `BTT_EnemyAttack(RowName="Crush")` |

### 明确「没发生」的事（不要写进文档）

- `BTS_UpdateAIState` **零改动**（初稿的「BTS 写黑板布尔」方案被拍板否决）。
- 黑板**没有**新增键（`TargetGuarding` 不存在于 `BB_Enemy`）。
- 无新接口、无分发器变化、无 `ST_AttackData` 结构体变化、无玩家侧改动。
- 敌人攻击执行层 `BPC_AttackTrace` 零改动（通知开窗、还令牌、回流全部复用）。

### 行为

- 玩家 `ActionState == Guard` 且 2D 距离 ≤200 且 Crush 冷却（6s）完成 → 敌人 Selector 优先选 Crush；冷却期内回落 Sweep/Common。
- 破防链零新代码：高 `PoiseDdamageRate` → 格挡扣轫 → `BreakPoise` → `HandleGuardBreak`（约 1.1s 惩罚）；完美格挡 Crush 仍免伤 + 清 CD + 反击窗口。
- Exec 闸门（EXEC-01）在 BTS，原样保留；令牌 / Attack CD 闸门不变。

## 二、文档修改清单

1. `docs/01-character-base.md`
   - `E_AttackType` 表追加一行：`Crush`｜破防重击（近距离慢招，高削轫打穿格挡）；注明「共 4 值，追加末尾」。
2. `docs/03-enemy.md`
   - 「`BTS_UpdateAIState` 决策流程」节之后 / 攻击时序节附近，补一小节「攻击选招（BT Selector）」：
     - 选招在 BT 分支 + `BTT_EnemyAttack`，BTS 只发 `AI_SetState(Attack)`；
     - Crush 分支（Sweep 之前）= `BTD_TargetGuarding`（玩家 Guard，只读）+ 距离 ≤200 + Cooldown 6s + RowName `Crush`；
     - 说明自定义 BTD 目录 `Enemy/AI/Decorator/`、只读权限、Observer Aborts = None；
     - `DT_EnemyAttacks` 的 Crush 行要点（高 PoiseDdamageRate）。
   - 全文若有「三招 / 现有三招」字样 → 改为「四招（Sweep / Common1 / Common2 / Crush）」。
   - 黑板读写权限表**不用改**（BTD 行原本就是「只读 ✅ / 写 ❌」）。
3. `docs/12-audit.md`
   - 校对差异清单追加一行：`ATK-01 Crush 已落地（2026.12.13）`——新增 BTD_TargetGuarding、E_AttackType+Crush、DT_EnemyAttacks+Crush 行、BT Selector 分支；接口数不变 150。
4. `docs/tasks/README.md`
   - 关键词表新增一行：`ATK-01 | ATK-01-crush-implement.md | DeepSeek | 需编辑器在线 | **已完成**`；
   - `DESIGN-ATK-EXPAND` 行状态改为：**已完成（设计；Crush 已落地，Slam 待立项）**。
5. `docs/16-atk-expand-design.md`
   - 第 7 节 Phase 1 条目加「✅ 已完成（2026.12.13）」；Phase 2（Slam）保持待办。
   - 在 2.1 节已有修订说明的基础上，补一行实施结论：BTD 方案已落地，BTS 零改动、黑板零新增。
6. 全文搜索 `合计 150` / `接口数 150`：保持 150，不改数字。

## 三、红线

```
✗ 只改 Markdown；不碰任何 .uasset / 蓝图 / 配置
✗ 不改 README.md（历史行由 Claude 负责；发现未改先停并回报）
✗ 不 git commit / push
✗ 接口数一律保持 150；发现对不上就停
✗ 不要写「BTS 改造 / 黑板 TargetGuarding」等被否决的初稿内容（以本包事实清单为准）
```

## 回报格式

按 `docs/tasks/README.md` 通用格式回报：

```text
完成：SYNC-ATK-01
改动文件：<列表>
接口数变化：150 → 150
未完成/偏差：<逐条列出，没有写「无」>
PIE 验证结果：不适用（文档任务）
```

完成后回传 Claude 审核会话做最终校对。
