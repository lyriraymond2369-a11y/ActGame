# TASK CRUISE-05：行为树巡航子树 + BTT 刷新路径点

- 执行者：Composer（涉及行为树结构与 Abort 时序）
- 前置：CRUISE-01 ~ CRUISE-04 全部完成
- 接口计数：不变（150）

## 目标

在行为树中让敌人在 `Idle`（无感知目标）时按路线巡逻；感知到目标或受击时立即中断。

## 操作清单

### 1. 新建 BTT：`BTT_UpdatePatrolPoint`

```text
Receive Execute AI
  ├─ Get Owner → Get Component by Class(BPC_AI) → Cast To BPI_AI
  ├─【接口】AI_GetPatrolRoute() → (PatrolRoute, bLoop)
  │    PatrolRoute 无效 → Finish Execute(false)
  ├─【接口】PatrolRoute.GetPatrolPointCount() → Count
  ├─ 当前 PatrolIndex = 黑板 Get Value as Integer("PatrolIndex")
  ├─ NextIndex = PatrolIndex + 1
  ├─ NextIndex >= Count:
  │     ├─ bLoop = true  → NextIndex = 0
  │     └─ bLoop = false → Finish Execute(false)（巡航结束）
  ├─【接口】AI_HandlePatrolIndex(NextIndex)
  └─ Finish Execute(true)
```

### 2. 巡航子树 `BT_EB_Patrol`

```text
Sequence（Loop）
├─ BTT_UpdatePatrolPoint（刷新 InterestPoint）
├─ MoveTo（MoveTo Location = 黑板 InterestPoint，Acceptable Radius = 50）
│     └─ 进入前【接口】BPI_Motor.SetMoveSpeed(PatrolSpeed)
└─ Wait（Wait Time = 1.5，与 BP_PatrolRoute.DefaultWaitTime 对齐）
```

挂载位置（BT_EnemyBase 顶层 Selector）：

```text
Selector
├─ Dead
├─ Hit / KnockDown
├─ Attack
├─ Chase（黑板 TargetActor 已设置）
├─ Patrol（黑板 TargetActor 未设置，且 AI_GetPatrolRoute 返回非空）
│   └─ BT_EB_Patrol
└─ IdleFallback
```

### 3. Abort 配置（关键）

`Patrol` 分支加 Decorator/Blackboard 条件：

- `TargetActor` **Is Set** → 中断巡航；
- 或 `AIState != Idle` → 中断巡航。

巡航任务 Abort 时：**只停止当前巡逻任务**，不清空 `TargetActor`、不重置 `PatrolIndex`、不强行写状态。

### 4. 目标丢失回 Idle

`Chase` 目标失效后，`TargetActor` 清空 → AI 回 `Idle` → 巡航子树从**当前 `PatrolIndex` 继续**，不要重置到 0。

## 验收标准

| 场景 | 预期 |
| --- | --- |
| 路线有效、无目标 | 敌人按点循环巡逻，每点等待 |
| 巡逻中发现玩家 | 立即中断巡逻 → Chase（ChaseSpeed） |
| 巡逻中听到声音/受击 | 立即中断 → Chase/受击分支 |
| 目标丢失回 Idle | 从当前点继续巡逻，不回起点 |
| 无路线 | 原地 Idle，不错乱 |
| 路线 bLoop=false | 到末尾后停止巡逻，原地 Idle |

## 注意

- 不改 `BPI_AI` / `BPI_Motor` / `BPC_AI`，它们由 CRUISE-03/04 提供。
- 若 `MoveTo` 无法直接设速度，用「Chase 在 ApplyState 设 ChaseSpeed、Patrol 子树进入时设 PatrolSpeed、Abort 时不改速度」的分工。
- 必须核对 `BTTask_MoveTo` 引用的黑板键名与 `InterestPoint` 一致。

## 回报格式

按 `docs/tasks/README.md` 通用格式回报。
