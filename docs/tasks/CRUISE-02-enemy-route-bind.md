# TASK CRUISE-02：敌人绑定路线（方案 B）

- 执行者：DeepSeek
- 前置：CRUISE-01
- 接口计数：合计 145 → **146**（BPI_EnemyBase +1）

## 目标

因为 `BPC_AI` 在 AIController 上、关卡编辑器不暴露其组件实例，**路线引用放在 `BP_EnemyBase`（关卡中可放置的实例）上**，再经接口提供给 `BPC_AI`。

## 操作清单

### 1. `BP_EnemyBase` 新增变量（Instance Editable = true）

| 变量 | 类型 | 默认 |
| --- | --- | --- |
| `PatrolRoute` | `BP_PatrolRoute` 对象引用 | None |

### 2. `BPI_EnemyBase`（现 2 个函数）新增接口函数

| 函数 | 输入 | 输出 |
| --- | --- | --- |
| `GetPatrolRoute` | 无 | `PatrolRoute`（`BP_PatrolRoute` 对象引用） |

### 3. `BP_EnemyBase` 实现

```text
GetPatrolRoute()
  └─ Return PatrolRoute（成员变量；未设置时返回 None）
```

### 4. 关卡摆放

在 `BP_EnemyBase` 实例的 Details → `PatrolRoute` 指定 `BP_PatrolRoute` 实例。

## 验收标准

1. 关卡中每个敌人实例的 `PatrolRoute` 可在 Details 面板单独设置。
2. `BPI_EnemyBase.GetPatrolRoute` 能返回该实例的路线（None 时返回 None）。
3. 接口总览：`BPI_EnemyBase` 2 → 3，合计 146。

## 注意

- 只加「读取」接口；不要新增 `SetPatrolRoute`，路线由关卡实例配置。
- 不要改 `BPC_AI`，那是 CRUISE-03 的事。

## 回报格式

按 `docs/tasks/README.md` 通用格式回报。
