# TASK CRUISE-03：BPI_AI 三个巡航接口 + BPC_AI 实现

- 执行者：DeepSeek
- 前置：CRUISE-01、CRUISE-02
- 接口计数：合计 146 → **149**（BPI_AI 11 → 14，+3）

## 目标

在 `BPC_AI` 中管理「路线缓存 + 巡逻索引 + 黑板 InterestPoint」，暴露三个接口供行为树使用。

## 操作清单

### 1. `BPC_AI` 新增成员变量

| 变量 | 类型 | 默认 | 说明 |
| --- | --- | --- | --- |
| `PatrolRoute` | `BP_PatrolRoute` 对象引用 | None | 从 Pawn 侧读取后缓存 |
| `PatrolIndex` | Integer | -1 | 当前巡逻点；-1 表示未开始 |

### 2. `BPC_AI` BeginPlay 读取路线

```text
BeginPlay
  ├─ AIOwner → Get Controlled Pawn
  ├─ Pawn 实现 BPI_EnemyBase? →【接口】GetPatrolRoute()
  └─ PatrolRoute = 返回值（None 则不巡航）
```

### 3. `BPI_AI` 新增接口函数（精确名称）

| 函数 | 输入 | 输出 |
| --- | --- | --- |
| `AI_GetPatrolRoute` | 无 | `PatrolRoute`（BP_PatrolRoute）、`bLoop`（Boolean） |
| `AI_HandlePatrolIndex` | `NewIndex`（Integer） | 无 |
| `AI_ClearPatrolIndex` | 无 | 无 |

### 4. `BPC_AI` 接口实现

```text
AI_GetPatrolRoute()
  ├─ PatrolRoute 有效? bLoop = PatrolRoute.bLoop : bLoop=false
  └─ Return (PatrolRoute, bLoop)

AI_HandlePatrolIndex(NewIndex)
  ├─ PatrolRoute 无效 → Return
  ├─ PatrolRoute.GetPatrolPoint(NewIndex)【接口】
  │    bIsValid=false → Return
  ├─ 黑板 Set Value as Vector("InterestPoint", PointComponent.GetWorldLocation)
  ├─ 黑板 Set Value as Integer("PatrolIndex", NewIndex)
  └─ PatrolIndex = NewIndex（成员变量同步）

AI_ClearPatrolIndex()
  ├─ 黑板 Set Value as Integer("PatrolIndex", -1)
  ├─ 黑板 Set Value as Vector("InterestPoint", (0,0,0))
  └─ PatrolIndex = -1
```

### 5. 黑板新增键

| 键 | 类型 |
| --- | --- |
| `InterestPoint` | Vector |
| `PatrolIndex` | Integer |

（`PatrolRoute` 不进黑板，走接口获取。）

## 验收标准

1. 三个接口在 `BPI_AI` 中存在、`BPC_AI` 已实现。
2. 敌人在关卡设置路线后，BeginPlay 后 `PatrolRoute` 非空。
3. 手动调用 `AI_HandlePatrolIndex(0)`，黑板 `InterestPoint` 等于 0 号点世界坐标。
4. 接口总览：`BPI_AI` 11 → 14，合计 149。

## 注意

- 只动 `BPC_AI`、`BPI_AI`、黑板键；不改行为树（CRUISE-05）。
- `PatrolIndex = -1` 时，下一步由 BTT 计算 `NextIndex = PatrolIndex + 1`（首点从 0 开始）。

## 回报格式

按 `docs/tasks/README.md` 通用格式回报。
