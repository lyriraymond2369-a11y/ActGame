# TASK CRUISE-01：BP_PatrolRoute 路线 Actor + BPI_PatrolRoute 接口

- 执行者：DeepSeek
- 前置：无
- 接口计数：合计 143 → **145**（BPI_PatrolRoute 新建，+2）

## 目标

建立可复用的巡逻路线资产：路线 Actor 按「巡逻点数组顺序」保存路线，并暴露两个只读接口供 AI 读取。

## 操作清单

### 1. 新建枚举？无。新建蓝图资产：

```text
Content/Enemy/AI/Patrol/BP_PatrolRoute  （父类：Actor）
Content/Enemy/AI/Patrol/BPI_PatrolRoute （蓝图接口）
```

### 2. `BP_PatrolRoute` 组件结构

```text
SceneRoot（DefaultSceneRoot）
├─ PatrolPoint_00（SceneComponent）
├─ PatrolPoint_01（SceneComponent）
└─ PatrolPoint_02（SceneComponent）
```

每个巡逻点加 `ArrowComponent` 可选（仅用于编辑器内看朝向），真正的点引用仍指向 SceneComponent。

### 3. `BP_PatrolRoute` 变量（全部 Instance Editable）

| 变量 | 类型 | 默认 |
| --- | --- | --- |
| `bRouteEnabled` | Boolean | true |
| `bLoop` | Boolean | true |
| `DefaultWaitTime` | Float | 1.5 |
| `AcceptanceRadius` | Float | 50 |
| `PatrolPoints` | SceneComponent 对象引用数组 | 空 |

### 4. `BPI_PatrolRoute` 接口函数（精确名称）

| 函数 | 输入 | 输出 |
| --- | --- | --- |
| `GetPatrolPoint` | `Index`（Integer） | `PointComponent`（SceneComponent）、`bIsValid`（Boolean） |
| `GetPatrolPointCount` | 无 | `Count`（Integer） |

### 5. `BP_PatrolRoute` 实现两个接口

```text
GetPatrolPoint(Index)
  ├─ PatrolPoints.IsValidIndex(Index)?
  │    False → PointComponent=None, bIsValid=false
  │    True  → PointComponent=PatrolPoints[Index], bIsValid=true
  └─ Return

GetPatrolPointCount()
  └─ Return Length(PatrolPoints)
```

### 6. 编辑器可视化（可选但建议）

Construction Script 中按数组顺序用 `Draw Debug Line` 连接各点（只画线，不修改数组、不自动排序、不自动增删点）。

### 7. 关卡摆放

在 `L_Start` 放一个 `BP_PatrolRoute`，摆 3 个点，`PatrolPoints` 数组按顺序填 3 个引用。

## 验收标准

1. 路线实例在关卡中可见、点可调位置。
2. `GetPatrolPointCount` 返回数组长度。
3. `GetPatrolPoint` 越界返回 `bIsValid=false`。
4. 接口总览：新增 `BPI_PatrolRoute` 行（2 个函数），合计 145。

## 回报格式

按 `docs/tasks/README.md` 通用格式回报。
