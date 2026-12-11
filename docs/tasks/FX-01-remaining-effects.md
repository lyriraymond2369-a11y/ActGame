# TASK FX-01：特效层剩余类型接入（ExecutionBurst / SweepDust）

- 执行者：DeepSeek
- 前置：需先准备好对应 Niagara 资产（美术侧）
- 接口计数：不变

## 目标

把 `E_EffectType` 中已有但尚未使用的两个枚举值接入实际调用点。

## 操作清单

### 1. 需先准备（美术侧）

| 枚举值 | Niagara 资产 |
| --- | --- |
| `ExecutionBurst` | 处决爆发特效（如 `NS_ExecutionBurst`） |
| `SweepDust` | 横扫尘土（如 `NS_SweepDust`） |

若资产未就绪，本任务暂停并回报「缺资产」。

### 2. `DT_Effects` 补行（行名 = 枚举值名）

| 行名 | EffectAsset | bAttachDefault | LifeSpan |
| --- | --- | --- | --- |
| `ExecutionBurst` | 对应 NS | false | 0 |
| `SweepDust` | 对应 NS | false | 0 |

### 3. 调用点

1. **ExecutionBurst**：处决打击帧（`OnGrabDamage` 应用处），在目标位置 `PlayEffectByTransform(ExecutionBurst, MakeTransform(ImpactPoint, 朝向, 1))`。
2. **SweepDust**：横扫攻击（`Sweep` 招）挥出瞬间，在敌人脚前位置播放。

> 调用点具体所在函数/节点：**需在编辑器核对**（处决伤害应用函数、Sweep 攻击窗口）。

## 验收标准

| 场景 | 预期 |
| --- | --- |
| 处决命中帧 | ExecutionBurst 在目标身上爆发 |
| 横扫挥出 | SweepDust 在脚前扬起 |
| 枚举/调用后 | `PlayEffect` / `PlayEffectByTransform` 正常查表播放 |

## 回报格式

按 `docs/tasks/README.md` 通用格式回报；缺资产时回报「缺：<资产名>」并停止。
