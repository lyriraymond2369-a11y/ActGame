# TASK CRUISE-04：BPI_Motor.SetMoveSpeed + BPC_Motor 实现

- 执行者：DeepSeek
- 前置：无（可与 CRUISE-01~03 并行）
- 接口计数：合计 149 → **150**（BPI_Motor 9 → 10，+1）

## 目标

让 AI 能在「巡航 / 追击」间切换移动速度。AI 的 `MoveTo` 使用 `CharacterMovement.MaxWalkSpeed`，所以速度控制就是设置它。

## 操作清单

### 1. `BPI_Motor` 新增接口函数

| 函数 | 输入 | 输出 |
| --- | --- | --- |
| `SetMoveSpeed` | `Speed`（Float） | 无 |

### 2. `BPC_Motor` 接口实现 `SetMoveSpeed`

```text
SetMoveSpeed(Speed)
  ├─ Get Owner → Get Character Movement
  ├─ CharacterMovement.SetMaxWalkSpeed(Speed)
  └─ OriginalMaxSpeed = Speed    ← 关键：同步，保证动作位移后恢复正确速度
```

**必须同步 `OriginalMaxSpeed`**：`BPC_Motor` 的 `SetMotionScale` / 动作位移结束后用 `OriginalMaxSpeed` 恢复 `MaxWalkSpeed`。只改前者会在「攻击位移收尾」时把速度拉回旧值。

### 3. 速度值存放

在 `BP_EnemyBase` 或 `BPC_AI` 增加（推荐 `BPC_AI`，Instance 不必暴露）：

| 变量 | 类型 | 默认 |
| --- | --- | --- |
| `PatrolSpeed` | Float | 150 |
| `ChaseSpeed` | Float | 350 |

### 4. 设置点

```text
进入 Chase（BPC_AI 的 ApplyState / 状态切换处）
  →【接口】BPI_Motor.SetMoveSpeed(ChaseSpeed)

巡航子树 MoveTo 前（行为树任务，CRUISE-05 接）
  →【接口】BPI_Motor.SetMoveSpeed(PatrolSpeed)

受击 / 攻击 / 死亡
  → 不改速度（动作位移或静止接管）
```

## 验收标准

1. `SetMoveSpeed(200)` 后敌人 `MaxWalkSpeed = 200`。
2. 攻击位移结束后 `MaxWalkSpeed` 恢复为当前设置值（而非旧值）。
3. 接口总览：`BPI_Motor` 9 → 10，合计 150。

## 需在编辑器核对

1. `BPI_Motor` 当前函数数是否 9（以「我的蓝图→函数」为准；不一致则回报实际值）。
2. 敌人 `CharacterMovement.MaxWalkSpeed` 当前实际值（决定 PatrolSpeed/ChaseSpeed 填多少）。

## 回报格式

按 `docs/tasks/README.md` 通用格式回报。
