# TASK EXEC-01：敌人攻击决策前检查玩家 Exec 状态

- 执行者：DeepSeek（逻辑小改动，链路已核实）
- 前置：**需 UE 编辑器运行 + unreal-mcp 在线**
- 接口计数：不变（150）

## 目标

玩家处于处决状态（`E_ActionState.Exec`）时，敌人不进 Attack 分支，避免对处决中的玩家出招。

## 已核实的现状（DeepSeek 上一轮确认，可直接使用）

- `BPI_ActionState` 查询函数：`GetActionState`（返回 `E_ActionState`）
- `E_ActionState` 含 `Exec` 值
- 拿到玩家 ActionState：`BPI_Player.GetActionStateComponent`【接口】→ Cast 后【接口消息】`GetActionState`
- `BTS_UpdateAIState` 已在读黑板 `TargetActor`、`DistanceToTarget`、`AttackDistance`

## 操作清单

在 `BTS_UpdateAIState` 的「距离 <= AttackDistance → 进入 Attack」判定处，加一道前置条件：

```text
进入 Attack 之前：
  ├─ TargetActor 有效
  ├─ TargetActor 实现 BPI_Player？
  │     ├─ 是 →【接口】GetActionStateComponent → Cast To BPI_ActionState
  │     │       →【接口】GetActionState()
  │     │       → == Exec？ 是 → 跳过 Attack（保持 Chase）
  │     │                  否 → 正常进入 Attack
  │     └─ 否 → 正常进入 Attack
  └─ 原判定逻辑保持
```

注意：

- 查询走接口消息，不 Cast 到 `BPC_ActionState` 具体类。
- 仅挡 `Exec`；其他状态（Guard/Dodge 等）不在此处理，保持现有行为。
- 不要新增接口，不改 `E_ActionState`。

## 验收标准

| 场景 | 预期 |
| --- | --- |
| 玩家正常移动/攻击 | 敌人照常进入 Attack |
| 玩家处于 Exec | 敌人在攻击距离内也**不**出招，保持接近/待机 |
| 处决结束 | 敌人恢复正常攻击决策 |

## 回报格式

按 `docs/tasks/README.md` 通用格式回报。
