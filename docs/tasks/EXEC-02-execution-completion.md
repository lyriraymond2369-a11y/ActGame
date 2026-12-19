# TASK EXEC-02：背刺处决伤害与死亡物理收尾

- 执行者：Composer（流程 / 设计复核）+ 用户在 UE 编辑器人工操作；C++ 仅在方案明确需要时由 AI 产出
- 前置：`DESIGN-BACKSTAB` 已定稿（`docs/14-backstab-design.md`）；执行环境可打开 UE 编辑器
- 任务状态：**阶段 1 / 阶段 2 已由用户在编辑器实施并跑通（2026.12.19）**；本包正文保留为任务原文，实际落点与包内设计有差异，见下方「实施结果」。剩余待核对项见 `docs/12` ⑲。
- 接口基线：实施前 150；**实施后实际 153**（`BPI_Execution` 4 → 5、`BPI_AttackTrace` 9 → 8、`BPI_CharacterBase` 12 → 15，已按编辑器「我的蓝图 → 函数」面板核实）。包内原写的「`BPI_Combat` 13 → 14、合计 151」**未采用**。

## 实施结果（2026.12.19）

- **伤害入口**：`BPI_Execution` 新增【接口】`OnGrabDamage()`（`BPC_Combat` / `BPC_AttackTrace` 双端实现）；`BPI_AttackTrace.OnGrabDamage()` 移除；`AN_GrabDamage` 统一走 `BPI_Execution.OnGrabDamage`（沿用 `AN_GrabLoopStart` 的双路探测取组件，Cast 目标为接口，不再按 Owner 分叉）。
- **伤害结算**：`BPC_Combat` 只对本次有效的处决 / 背刺演出实例响应（判型 `Backstab`、目标有效且存活、单次结算守卫防重），经目标 `BPI_CharacterBase.GetAttributeComponent` → `BPI_Attribute.ReceiveExecutionDamage(1.0)`；通知内不重复播死亡 / RagDoll / 溶解。
- **处决 / 死亡物理收尾统一**：处决死亡用 `E_DeathType.Execution`（死亡动画绑定置空，不参与正常死亡动画分派，`None` 仍只表示「无 / 未设置」）；`AN_DeathToRagdoll`（`Code/AnimNotify/`）为两端通用通知；收尾统一走 `BPI_CharacterBase.PlayDeadEffect`（守卫 `IsDead` → 死亡特效 → 定时销毁，玩家与敌人两端相同）；攻击者 `HandleExecutionCompleted` 在受害者已死时只清处决记录；`BPC_AI` / `BT_EnemyBase` / `BTT_PlayEnemyDeath` 死亡分支随之调整。
- **待核对**：玩家死亡 UI 弹出与 `PlayDeadEffect` 定时销毁的先后；`PlayDeadEffect` / `StartRagdoll` 的精确签名；死亡分支的节点级改动；包内阶段 0 的逐项审计记录未在文档留档。

## 目标

完成现有处决链上的玩家背刺入口与打击帧伤害，并为玩家 / 敌人处决死亡后的物理模拟确定统一、可执行的设计和接入步骤。

本任务需分别处理，不能把下列现状混为一个已完成的功能：

1. **敌人发起处决时对玩家的伤害**：已有设计基础，先审查并保留现有链路，不重做、不回归。
2. **玩家背刺对敌人的处决伤害**：当前未完成，须由 `Montage_Stealth_Applier` 的打击帧通知触发并经 `BPI_Attribute.ReceiveExecutionDamage` 结算。
3. **处决致死后的 RagDoll**：玩家与敌人都没有完整设计。本包要求先分别设计两侧流程，经过审核后再执行资产接线。不得直接假设现有敌人死亡 RagDoll 通知可以覆盖玩家，也不得未经决定就删除死亡蒙太奇、死亡 UI 或溶解流程。

## 已确认设计（执行时不得自行改动）

- 玩家沿用 `IA_Execute → TryEnterState(Exec) → GetExecuteTarget → BPI_Combat.DoExecution(TargetActor)`。
- `GetExecuteTarget` 保持当前通道检测语义，只交付最近命中的 Actor；墙体先命中时不穿透寻找后方敌人。角色蓝图不承担敌人存活或处决资格判断。
- Combat 初级过滤只做目标有效性、敌人身份和存活判断。新增【内部函数】`JudgeExecuteType(TargetActor)`，先判断现有正常倒地处决，再判断背刺，最后返回类型。
- 新增蓝图枚举 `E_ExecutionType`，值为 `None`（空值保护）、`Normal`、`Backstab`。`JudgeExecuteType` 返回 Normal 时不再检查背刺。
- 背刺只允许普通敌人 `AIState == Idle`，`Idle` 即视为没有目标，不另查 `AI_GetCurrentTarget`；玩家在敌人背后半角 <60°、水平距离 ≤200cm。当前不做高度差、玩家朝向或额外范围判定。
- 普通敌人背刺伤害 100%，精英暂不开放。背刺安静，不调用 `Report Noise Event`，不主动唤醒周围敌人。
- 背刺数据行使用 `DT_Executions.Backstab`，攻方 `Montage_Stealth_Applier`，受方 `Montage_Stealth_Applyee`。普通处决与敌人投技的随机选行必须排除 `Backstab`。
- **实际（2026.12.19）**：`AN_GrabDamage` 统一走 `BPI_Execution.OnGrabDamage()`（`BPC_Combat` / `BPC_AttackTrace` 双端实现），`BPI_AttackTrace.OnGrabDamage()` 已移除；原计划「保留敌人路由 + 新增玩家路由 `BPI_Combat.OnGrabDamage()`」未采用。
- 复用处决 FOV、双方顿帧、局部慢速，遵守时间缩放的恢复规则。

## 阶段 0：现状审计（先做，不能跳过）

在 UE 编辑器中检查下列蓝图 / 资产面板，形成简短核对记录。**不要只靠 `.uasset` 字符串扫描推断节点图。**

| 核对对象 | 必须确认 |
|---|---|
| `BP_Player` 的 `IA_Execute` 链 | `TryEnterState` 失败分支、`GetExecuteTarget` 的实际通道 / 最近命中与遮挡语义、无目标时是否会恢复 `Exec`。保持当前链路结构。 |
| `BPC_Combat.DoExecution` | 当前目标初筛、正常倒地处决资格、行选择、攻受 Montage、伤害函数、无效目标和播放失败的收尾入口。确认正常处决路径具体节点后再拆 `JudgeExecuteType`。 |
| `BPI_Execution.CanBeGrabbed` 与敌人实现 | 当前允许的 AI 状态及通用禁抓条件。背刺站立目标不能通过扩大普通处决资格来放行；背刺资格独立判断。 |
| `AN_GrabDamage` | 当前 Owner 获取链、敌人目标组件获取和 `OnGrabDamage` 的精确调用顺序。按原样保存敌人路径。 |
| `BPI_Attribute.ReceiveExecutionDamage` / `BPC_Attribute` | 实际返回值、致死时 `OnDamageApplied` / `IsDead` / 死亡状态的既有触发顺序。不得从通知再手动触发第二次死亡处理。 |
| 敌人死亡链 | `BPC_AI` 死亡入口、`BPC_AttackTrace` 蒙太奇结束、`AN_DeathToRagdoll`（两端通用，原文档误写 `AN_Enemy_DeathToRagdoll`）、Ragdoll、`StartDissolve` 与 Actor 销毁的顺序。记录执行死亡当前走哪条分支。 |
| 玩家死亡链 | `BPC_Combat` 死亡 Montage 完成、`StartDissolve`、尸体保留、死亡 UI 显示的顺序。检查 Ragdoll 与网格体 / 胶囊 / UI 是否存在冲突。 |
| 配对动画与数据 | `Montage_Stealth_Applier` / `Montage_Stealth_Applyee` 的 Skeleton、Slot、Section、根运动、打击帧、Montage Notify 支持；`DT_Executions` 的字段与行选择规则。 |

如果审计发现接口、死亡回调或资产实际签名与本文不符，先报告差异并修正本任务的操作说明，不猜节点名或参数。

## 阶段 1：实现背刺判型与 AN 伤害路由

### 1.1 `E_ExecutionType` 与 Combat 判型

由用户在编辑器中创建蓝图枚举 `E_ExecutionType`，值 `None` / `Normal` / `Backstab`。枚举只用于 `BPC_Combat` 内部 Switch，不改 `E_ActionState`，不新增黑板键。

在 `BPC_Combat` 中由用户按人工指引调整：

```text
DoExecution(TargetActor)
  → 初级过滤：TargetActor 有效 / 为敌人 / 存活
  → JudgeExecuteType(TargetActor)【内部函数，新增】
       ① 现有正常倒地处决条件成立 → Normal
       ② 否则背刺条件成立 → Backstab
       ③ 否则 → None
  → Switch
       Normal   → 原正常处决路径，保持行为不变
       Backstab → 独立点名 Backstab 行，走配对演出
       None     → 不播放、不造成伤害，执行现有状态回退
```

`JudgeExecuteType` 的背刺判断按定稿条件：普通敌人、`BPI_AI.AI_GetAIState() == Idle`、水平背后半角 <60°、水平中心距离 ≤200cm。Idle 分支不调用 `AI_GetCurrentTarget`。状态查询、组件获取与敌我判断跨组件一律走已存在 BPI，不 Cast 具体组件。普通处决的判定逻辑从初级过滤函数移出，归入类型判断的 Normal 分支。

### 1.2 `AN_GrabDamage` 统一入口（实际实施）

**用户在编辑器手动操作蓝图资产，已完成。** 实际链路沿用 `AN_GrabLoopStart` 的既有双路探测，最终 Cast 目标为接口：

```text
AN_GrabDamage Notify
  → 获取 Owner
  → 双路探测：先 GetAttackTraceComponent，为空再 GetCombatComponent
  → Cast To BPI_Execution
  → BPI_Execution.OnGrabDamage()   （双端实现：敌人 BPC_AttackTrace / 玩家 BPC_Combat）
```

原设计是「敌人分支 + 玩家分支分别调两个接口」，实际改为统一入口，不再按 Owner 的 `BPI_EnemyBase` / `BPI_Player` 分叉。

### 1.3 新增 `BPI_Execution.OnGrabDamage()`（实际落点）

- 在 `BPI_Execution` 新增【接口】`OnGrabDamage()`，由 `BPC_Combat`（玩家攻方）与 `BPC_AttackTrace`（敌人攻方）双端实现；`BPI_AttackTrace` 上的同名接口已移除。签名以编辑器面板为准。
- `BPC_Combat` 只允许当前有效的处决演出实例响应通知；必须确认判型为 Backstab、目标引用有效、目标仍存活、打击尚未结算。
- 在扣血前设置单次结算守卫，防止通知被重复触发导致多次伤害。此守卫只表示本次执行的打击是否已结算，演出收尾时复位，不作为跨执行状态来源。
- 通过目标 `BPI_CharacterBase.GetAttributeComponent()` → `BPI_Attribute.ReceiveExecutionDamage(1.0)` 造成普通敌人必杀伤害。精英在判型阶段拒绝，不能进入此回调。
- 正常处决的敌人攻击玩家伤害仍按阶段 0 核实的既有敌侧流程执行。本次只补背刺攻击者（玩家）路由，不改坏敌人原流程。
- 检查 `ReceiveExecutionDamage` 的致死事件链，保证由 Attribute / 既有死亡处理负责进入 Dead；`OnGrabDamage` 不重复播死亡 Montage、Ragdoll 或 Dissolve。

**接口计数（实际）：** `BPI_Execution` 4 → 5、`BPI_AttackTrace` 9 → 8、`BPI_CharacterBase` 12 → 15（新增 `GetEffectComponent` / `PlayDeadEffect` / `StartRagdoll`），合计 **150 → 153**（已按编辑器「我的蓝图 → 函数」面板核实）。原写的「`BPI_Combat` 13 → 14、合计 151」未采用。

### 1.4 数据与动画接入

用户在编辑器中完成：

1. 备份 `DT_Executions`，新增 `Backstab` 行，使用 `Montage_Stealth_Applier` / `Montage_Stealth_Applyee`，`ExecutionHealthPercent = 1.0`。Section、Motion Warping 与 `TargetLocationOffset` 按资产实际值配置，不猜默认值。
2. 在攻方 `Montage_Stealth_Applier` 的实际接触帧放置 `AN_GrabDamage`；受方不放伤害通知。
3. 在普通处决 / 敌人投技随机选行逻辑里明确排除 `Backstab`，背刺通过行名点播。
4. 目标在初级过滤或判型不满足时，普通处决原流程维持现状；背刺判型失败不得误用 Backstab 行。
5. 对 `DoExecution(None)` 与启动失败路径验证 `Exec`、无敌和目标状态复位，不重复调用 `TryEnterState`。

## 阶段 2：玩家 / 敌人处决死亡后的 RagDoll 设计与接入

**实际（2026.12.19）**：处决 / 死亡物理收尾已统一为 `AN_DeathToRagdoll`（两端通用）→ `BPI_CharacterBase.StartRagdoll` → `BPI_CharacterBase.PlayDeadEffect`（守卫 `IsDead` → 死亡特效 → 定时销毁，玩家与敌人两端相同）；处决死亡用 `E_DeathType.Execution`，其死亡动画绑定置空、不参与正常死亡动画分派。以下 2.1 / 2.2 保留为原任务要求。

### 2.1 需产出的设计决定

对玩家和敌人分别给出流程图，至少明确：

- 处决伤害确认致死的唯一入口，死亡状态何时进入，`E_DeathType.Execution` 如何选取。
- RagDoll 在处决打击帧立即开始，还是处决 Montage 完成后开始；若继续播放死亡 Montage，RagDoll 不得与 Montage 同时争夺骨骼姿态。
- 停止 / 覆盖哪些 Montage，取消哪些 Timer、Notify、Motion Warping 与攻击窗口。
- Skeletal Mesh 的物理资产 / Physics Asset、碰撞配置、Capsule / CharacterMovement 停用顺序，以及如何避免角色弹飞或穿地。
- 玩家 RagDoll 与现有死亡 UI、溶解的关系（实际：玩家同样按定时销毁，不再保留尸体）；敌人 Ragdoll 与 `AN_DeathToRagdoll`（两端通用）、`StartDissolve`、销毁的关系。
- 处决演出双方的清理归属：受害者进入 Dead / RagDoll 后，攻击者 Montage 完成回调不得恢复受害者的正常 AI / ActionState。
- 无 Physics Asset、蒙太奇中断、Actor 销毁、重复致死回调时的兜底。

设计应优先复用现有玩家死亡闭环与敌人死亡链，保留各自已有的 UI / 溶解行为。若现有目标资产缺 Physics Asset 或死亡顺序无法兼容，列为明确阻塞和所需资产，不编造物理参数。

### 2.2 设计确认后的人工作业

将审核通过的玩家与敌人 RagDoll 方案分别写成精确的编辑器操作指引，再由用户操作 `.uasset`。AI 不直接编辑蓝图、蒙太奇、Physics Asset、Skeleton 或其他资产。验收必须确认：处决死亡只进入一次 Dead / RagDoll，不再播放冲突 Montage，不重复结算伤害；玩家死亡 UI 正常显示、尸体处理符合确认方案；敌人死亡溶解与销毁按确认顺序完成。

若 RagDoll 设计尚未审核通过，**停止本阶段资产接线并回报**；可以继续完成阶段 1 的背刺伤害，但不得声称处决死亡物理收尾完成。

## 明确不做

- 不改 `BP_Player.GetExecuteTarget` 的通道形状、最近命中或遮挡语义。
- 不改 `IA_Execute` 输入，也不新增玩家朝向 / 高度差 / 全场敌人扫描。
- 不调整正常处决优先级、普通敌人既有处决伤害规则或敌人攻击玩家伤害链，除修复阶段 0 确认的直接阻断问题外。
- 不新增处决 Noise Event，不唤醒周边敌人。
- 不改 `E_ActionState`、不加黑板键、不新增攻击令牌规则。
- 不在 RagDoll 设计未审核前改死亡 Montage、Physics Asset、死亡 UI 或 Dissolve。
- AI 不直接编辑 `.uasset` / `.umap` / `.ini`，不执行 git commit / push。

## 验收清单

```text
□ 原 BP_Player 输入顺序和 GetExecuteTarget 最近通道命中 / 遮挡行为保持不变
□ Combat 初级过滤只做敌人身份与存活，JudgeExecuteType 先 Normal 后 Backstab
□ E_ExecutionType 为蓝图枚举，None / Normal / Backstab；None 不启动演出
□ 背刺条件精确为普通敌人 + AI Idle + 后方半角 <60° + 水平距离 ≤200cm
□ 不额外查询 AI_GetCurrentTarget，不加入高度差、玩家朝向或范围检测
□ Backstab 行使用已指定的 Applier / Applyee Montage，且不进入普通处决 / 投技随机池
□ AN_GrabDamage 统一走 BPI_Execution.OnGrabDamage（双端实现），重复通知只结算一次
□ 背刺在 Montage 打击帧只调用一次 ReceiveExecutionDamage(1.0)，无普通伤害重复结算
□ 普通敌人背刺必杀，精英不触发；不发 Noise Event
□ 阶段 0 中确认的敌人处决伤害玩家链路回归通过
□ DoExecution 返回 None / Montage 失败 / 打击前中断时，玩家 Exec、无敌和双方控制正确收尾
□ 阶段 2 有玩家与敌人两份 RagDoll 设计并经审核后才接线
□ 玩家处决死亡 RagDoll 与死亡 UI / 尸体 / Dissolve 无冲突
□ 敌人处决死亡 RagDoll 与 Death Montage / 溶解 / 销毁无重复或冲突
□ 接口面板核实：BPI_Execution 5 / BPI_AttackTrace 8 / BPI_CharacterBase 15 / BPI_Combat 13，合计 153
```

> **验收记录**：用户在编辑器已完成资产改动并跑通（处决伤害与处决致死物理收尾）；逐条勾选与 PIE 记录未在文档留档，按「未执行」处理，不臆造结果。待核对项见 `docs/12` ⑲。

## 回报格式

```text
完成：EXEC-02
阶段 0 审计：已核实项 / 差异 / 阻塞
阶段 1 改动：资产清单（蓝图侧写“用户已手动完成”或“待人工执行”）；接口数 150 → 153（实际）
阶段 1 PIE：逐条列出结果；未运行则明确写“未执行”
阶段 2 RagDoll 设计：玩家 / 敌人流程与审核状态
阶段 2 接线：已人工完成 / 待人工执行 / 因设计未审核而暂停
未完成 / 偏差：逐条列出
```
