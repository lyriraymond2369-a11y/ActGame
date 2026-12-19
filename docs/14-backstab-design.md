# 14，玩家背刺处决设计（DESIGN-BACKSTAB）

> 任务包：[DESIGN-BACKSTAB](tasks/DESIGN-BACKSTAB.md)。设计决定已由用户确认（2026.12.17）；**已于 2026.12.19 由用户在编辑器实施并跑通**（见文末「实施结果」）。本稿保留设计原文，其中两处与实际落点不同，已在对应位置标注：`OnGrabDamage()` 实际落在 `BPI_Execution`（而非 `BPI_Combat`），`AN_GrabDamage` 改为统一走 `BPI_Execution.OnGrabDamage`（而非按 Owner 双路分发到两个接口）。当前接口总数 **153**（原 150）。

## 设计概要

复用现有 `IA_Execute` 和处决输入链。`BP_Player` 保持现有职责，先 `TryEnterState(Exec)`，再通过 `GetExecuteTarget` 获取**前方通道最近命中的 Actor**，最后调用 `BPI_Combat.DoExecution(TargetActor)`。通道检测行为不变，墙体等对象先命中时不越过它寻找后方敌人。目标资格和处决类型统一由 `BPC_Combat` 判断。

`BPC_Combat` 先做目标初级过滤（是否为敌人、是否存活），再由新增【内部函数】`JudgeExecuteType(TargetActor)` 判定：正常倒地处决优先，其次背刺，均不成立则 `None`。`E_ExecutionType` 为蓝图枚举，值为 `None`（空值保护）、`Normal`、`Backstab`。正常处决资格不再塞进初级过滤函数。

首版背刺条件：目标为普通敌人、AI 状态为 `Idle`、玩家位于敌人背后半角小于 60°、水平距离 ≤200 cm。`Idle` 视为没有目标，不再单独查询 `AI_GetCurrentTarget`。暂不判高度差、玩家朝向偏差或额外范围检测。目标 Actor 仍由原有通道检测取得。普通处决优先于背刺。

## 判定条件与职责

### 玩家蓝图（输入与目标获取）

```text
IA_Execute
 → BPI_ActionState.TryEnterState(Exec)（保留当前入口与守卫，按现有蓝图路径）
 → 成功后 GetExecuteTarget
      · 原有前方通道检测
      · 只返回通道检测最近命中的 Actor
      · 墙体等非敌人物体先命中时，结果仍按原逻辑处理，不穿透去找敌人
 → 将 TargetActor 传给 BPI_Combat.DoExecution(TargetActor)
```

`GetExecuteTarget` 不判断敌人是否存活、是否可处决、是否普通敌人，也不决定背刺。以上职责在 Combat。原有节点顺序不在本设计中重排。`DoExecution` 返回 `None` 或准备失败时 `Exec` 的恢复路径需与现有实现核对，确保不会把玩家卡在 `Exec`；不得在未知情况下另加一套重复状态转换。

### Combat 初级过滤与类型判断

建议将原处决判断函数拆分职责，具体函数名以现有蓝图核对为准：

```text
BPC_Combat.DoExecution(TargetActor)
  → 原有初级过滤（职责收敛）
       · TargetActor 有效
       · TargetActor 属于敌人
       · TargetActor 存活
       · 其他当前已有的目标基础保护条件（编辑器核对）
  → JudgeExecuteType(TargetActor)【内部函数，新增】
       · 先判断是否满足现有正常倒地处决条件
           成立 → E_ExecutionType.Normal
       · 否则判断是否满足背刺条件
           普通敌人 + AIState == Idle + 背后角度 + 距离
           成立 → E_ExecutionType.Backstab
       · 都不成立 → E_ExecutionType.None
  → Switch on E_ExecutionType
       Normal   → 原有正常处决逻辑，保持行为不变
       Backstab → 背刺专用执行分支，点名 DT_Executions 的 Backstab 行
       None     → 不执行处决，按现有失败收尾处理
```

初级过滤函数**不再**判断目标是否满足正常处决条件。它只负责敌人身份与存活等基础资格；处决类型及正常倒地处决门槛由 `JudgeExecuteType` 统一判断。目标未通过初级过滤时无需继续判型。

### 背刺几何条件

| 条件 | 口径 | 说明 |
| --- | --- | --- |
| 敌人类型 | 普通敌人 | 精英暂不开放；当前没有确认的分类接口或字段，人工实施时用已有敌人类型配置白名单，不能猜字段。 |
| 敌人状态 | `BPI_AI.AI_GetAIState() == Idle` | 按用户指定，Idle 即视为无目标，不调用 `AI_GetCurrentTarget`。 |
| 背后角度 | 玩家相对敌人背后半角 <60° | 水平向量计算。等价于敌人 Forward 与「敌人指向玩家」方向点积 `< -0.5`；向量退化返回不成立。 |
| 距离 | 水平中心距离 ≤200 cm | 使用两 Actor 水平中心距离；通道检测仍是候选来源，不扩大为全场景查找。 |
| 高度 | 暂不判定 | 当前通道检测本身只会命中近似同高度目标，后续若检测形状变化再评估。 |
| 玩家朝向 | 暂不判定 | 暂无额外范围 / 朝向检测设计；不要加入 75° 条件。 |
| 可处决与存活 | 初级过滤中检查敌人身份与存活；正常处决具体资格由 `JudgeExecuteType` 优先判断 | 背刺不得用倒地处决的 `CanBeGrabbed` 成功条件作前置门槛，否则站立背刺永远无法成立。 |

## 处决优先级

用户确认正常处决优先于背刺。对初级过滤通过的同一个目标：

```text
正常倒地处决条件成立 → Normal，立即执行原处决，不再检查背刺
正常倒地处决条件不成立 → 检查背刺
背刺条件成立 → Backstab
两种条件均不成立 → None
```

这表示正常处决**判定通过**时优先，不是 `E_ExecutionType.Normal` 枚举值数值优先。枚举新值按规范追加在末尾，编辑器中值的实际序列需核对。

## 演出与伤害

### 正常倒地处决

`Normal` 分支继续走当前 `BPC_Combat.DoExecution` 已有逻辑，包括原有资格、数据行选择、玩家与受害者 Montage、对齐、伤害和收尾。不因背刺重构改变正常处决行为。普通处决行随机池必须排除 `Backstab`，背刺分支按行名点播。

### 背刺处决

- 复用 `DT_Executions`，新增 `Backstab` 行，攻方 `Montage_Stealth_Applier`，受方 `Montage_Stealth_Applyee`。在编辑器核对 Skeleton、攻受角色、Slot、根运动、Section、Motion Warping 与对齐偏移。不要再以 `Montage_Paired_Stealth_*` 为主方案。
- 复用既有双人处决播放与完成流程。进入背刺分支后保存本次目标和行名，确保中断、Montage 失败、受害者死亡都能按既有收尾规则清理状态、无敌、对齐和时间缩放。
- 普通敌人必杀，`ExecutionHealthPercent = 1.0`。精英暂不进入背刺分支。伤害使用既有【接口】`BPI_Attribute.ReceiveExecutionDamage(HealthPercent)`，不走普通 `ReceiveDamage`、破韧或架势伤害链。
- 在攻方 `Montage_Stealth_Applier` 打击帧放置 `AN_GrabDamage`。**实施落点（2026.12.19）**：`AN_GrabDamage` 改为统一调 `BPI_Execution.OnGrabDamage()`（`BPC_Combat` / `BPC_AttackTrace` 双端实现，原 `BPI_AttackTrace.OnGrabDamage` 已移除）；通知沿用 `AN_GrabLoopStart` 的双路探测取组件，Cast 目标为接口 `BPI_Execution`。`BPC_Combat` 对当前背刺演出做一次性伤害结算，重复通知不得重复扣血。受方不承担伤害通知。（设计原文：敌人仍调 `BPI_AttackTrace.OnGrabDamage()`，玩家攻方调新增【接口】`BPI_Combat.OnGrabDamage()` —— 未采用）
- 用户确认复用处决 FOV、双方顿帧、局部慢速。现有反馈接口沿用，顿帧与慢速遵循 README 规范串行并恢复原始时间膨胀。具体调用点与参数在实施时核对，不新增表现系统。
- 背刺完全静默。背刺逻辑不调用 `Report Noise Event`，不主动唤醒周围敌人，不给周围敌人写 `AI_HandleHit`。音效反馈仍可通过已存在的处决反馈播放，但不附带感知噪声事件。

### 收尾与失败保护

`JudgeExecuteType == None` 时不启动任何 Montage 或伤害。由于现有玩家蓝图先 `TryEnterState(Exec)`，实施时必须核对 `DoExecution(None)` 是否已有恢复玩家状态的路径。正常倒地处决与背刺共享入口时，失败清理要区分是否已开始演出，避免重复 `SetState`、误解除无敌或影响受害者状态。具体守卫以现有蓝图为准。

## 接口与资产清单

### 新增设计项（2026.12.19 已实施）

| 项目 | 类型 | 归属 | 接口计数 |
| --- | --- | --- | --- |
| `E_ExecutionType` | 蓝图枚举 | **已创建**：`Code/Enum/E_ExecutionType`（与 `E_Team` 同目录，CharacterBase 层枚举）；`None`、`Normal`、`Backstab`，空值保护值按项目枚举规则放置，其他值只追加 | 不计接口 |
| `JudgeExecuteType(TargetActor)` | 【内部函数】 | `BPC_Combat` | 不计接口 |
| `OnGrabDamage()` | 【接口】 | **实际落在 `BPI_Execution`**（`BPC_Combat` / `BPC_AttackTrace` 双端实现），供 `AN_GrabDamage` 调用；原 `BPI_AttackTrace.OnGrabDamage` 移除。设计原文写的是 `BPI_Combat` | `BPI_Execution` 4 → 5、`BPI_AttackTrace` 9 → 8 |
| `AN_GrabDamage` 统一入口 | 动画通知资产逻辑 | 统一调 `BPI_Execution.OnGrabDamage`（双路探测取组件，Cast 目标为接口） | 复用并迁移接口 |
| `DT_Executions.Backstab` | 数据行 | `DT_Executions` / `ST_GrabMoveData` | 不计接口 |
| `GetEffectComponent` / `PlayDeadEffect` / `StartRagdoll` | 【接口】 | `BPI_CharacterBase`（死亡 / 处决收尾统一链的配套函数，非背刺专属） | `BPI_CharacterBase` 12 → 15 |

> 合计接口数 **150 → 153**（已按编辑器「我的蓝图 → 函数」面板核实）。

`E_ExecutionType` 已创建为**蓝图枚举**（`Code/Enum/E_ExecutionType`，与 `E_Team` 同目录）。处决类型是所有角色共用的分类结果，归 **CharacterBase 层枚举**（见 [docs/01](01-character-base.md)），不放进 Player 专属枚举。当前分支消费方是蓝图 `BPC_Combat`，枚举承担蓝图 Switch 分流，不需要 C++ 反射或原生逻辑；符合蓝图资产配置层职责。值为 `None`、`Normal`、`Backstab`，实际枚举顺序以编辑器为准，并按规范只追加，不插入已有值中间。C++ 若未来需要直接消费，再独立评估迁移。

### 接口依赖（均以 README 接口总览及模块文档为准）

| 调用方向 | 接口 | 用途 |
| --- | --- | --- |
| `BP_Player` → ActionState | `BPI_ActionState.TryEnterState(Exec)` | 沿用当前处决输入的状态入口。 |
| `BP_Player` → Combat | `BPI_Combat.DoExecution(TargetActor)` | 目标交给 Combat 做初筛、判型和执行。 |
| Combat → CharacterBase | `BPI_CharacterBase.IsHostile(Target)` / `IsCharacterDead()` / `GetAttributeComponent()` | 初级目标过滤与取属性组件。 |
| Combat → Attribute | `BPI_Attribute.IsDead()` / `ReceiveExecutionDamage(HealthPercent)` | 存活判断与背刺伤害。具体初级过滤的现有节点以蓝图核对。 |
| Combat → EnemyBase / AI | `BPI_EnemyBase.GetAIComponent()`、`BPI_AI.AI_GetAIState()` | 判断敌人是否 `Idle`。不读取 `AI_GetCurrentTarget()`。 |
| 通知 → 攻方（玩家 / 敌人） | **实际** `BPI_Execution.OnGrabDamage()`（双端实现） | 在攻方打击帧执行处决 / 背刺伤害。 |
| Combat → 敌人 AttackTrace / Execution | `BPI_EnemyBase.GetAttackTraceComponent()`、`BPI_Execution.PlayExecutionVictim(RowName)` | 复用受害者 Montage 播放和处决收尾。 |
| Combat → 反馈组件 | `BPI_CharacterBase.GetCombatFeedbackComponent()`、`BPI_CombatFeedBack` 既有处决反馈函数 | 复用顿帧、局部慢速、命中音与相机路由。 |

以上接口名与签名依据 README 总览及 `docs/01`、`docs/02`、`docs/03`、`docs/06`。编辑器里的具体接线、枚举值、DataTable 字段默认值和通知执行顺序待人工核对。

## 验收要点

```text
□ BP_Player 原有 TryEnterState → GetExecuteTarget → DoExecution 的职责与通道命中规则不变
□ 墙体先命中时不越过墙体寻找后方敌人；GetExecuteTarget 不承担存活 / 可处决判定
□ Combat 初级过滤拒绝无效、非敌方或死亡目标；不判断倒地处决资格
□ 初级过滤通过后 JudgeExecuteType 先判现有正常倒地处决；成立即 Normal，不检查背刺
□ 正常处决不成立时才判普通敌人 Idle、背后半角 <60°、水平距离 ≤200 cm
□ Idle 分支不再单独查询 AI_GetCurrentTarget；不加入高度差或玩家朝向条件
□ 两种类型均不成立返回 None，不启动动画、不结算伤害；玩家 Exec 能按既有路径恢复
□ Backstab 点名播放，不进入正常处决或敌人投技随机池
□ AN_GrabDamage 统一走 `BPI_Execution.OnGrabDamage`（双端实现），重复通知只结算一次
□ Backstab 行只对普通敌人生效，一击必杀；精英暂时不能触发
□ 完全静默：无 Report Noise Event、无周边 AI_HandleHit / 主动唤醒
□ 处决 FOV、双方顿帧、局部慢速按既有链路生效且正确恢复
```

## 实施结果（2026.12.19）

资产侧由用户在编辑器手动完成并已跑通（处决伤害与处决致死物理收尾）；本节只记录与设计稿的差异与当前口径，逐条验收勾选未在文档留档。

- **伤害入口落点变了**：`OnGrabDamage()` 落在 `BPI_Execution`（`BPC_Combat` / `BPC_AttackTrace` 双端实现），`BPI_AttackTrace.OnGrabDamage()` 移除；`AN_GrabDamage` 统一走 `BPI_Execution.OnGrabDamage`。
- **通知不再按 Owner 分叉**：沿用 `AN_GrabLoopStart` 的双路探测（先 `GetAttackTraceComponent`、为空再 `GetCombatComponent`），Cast 目标为接口 `BPI_Execution`。
- **伤害结算**：`BPC_Combat` 只对本次有效的处决 / 背刺演出实例响应（判型 `Backstab`、目标有效且存活、单次结算守卫防重），经目标 `BPI_CharacterBase.GetAttributeComponent` → `BPI_Attribute.ReceiveExecutionDamage(1.0)`；通知内不重复播死亡 / RagDoll / 溶解。
- **处决 / 死亡物理收尾统一**：处决死亡用 `E_DeathType.Execution`（死亡动画绑定置空，不参与正常死亡动画分派，`None` 仍只表示「无 / 未设置」）；`AN_DeathToRagdoll`（`Code/AnimNotify/`）为两端通用通知；收尾统一走 `BPI_CharacterBase.PlayDeadEffect`（守卫 `IsDead` → 死亡特效 → 定时销毁，玩家与敌人两端相同）；攻击者 `HandleExecutionCompleted` 在受害者已死时只清处决记录。
- **接口数**：`BPI_Execution` 4 → 5、`BPI_AttackTrace` 9 → 8、`BPI_CharacterBase` 12 → 15（新增 `GetEffectComponent` / `PlayDeadEffect` / `StartRagdoll`），合计 **150 → 153**。
- **待核对**：玩家死亡 UI 弹出与 `PlayDeadEffect` 定时销毁的先后；`PlayDeadEffect` / `StartRagdoll` 的精确签名；`BTT_PlayEnemyDeath` / `BPC_AI` 死亡分支的节点级改动。详见 [docs/12 ⑲](12-audit.md)。
