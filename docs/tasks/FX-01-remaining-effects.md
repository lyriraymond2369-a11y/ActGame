# TASK FX-01：特效层剩余类型接入（ExecutionBurst / SweepDust）

- 执行者：DeepSeek（连线 / 填表）+ Claude 复核
- 前置：`FX-00`（`NS_ExecutionBurst` / `NS_SweepDust` 资产制作）—— **已完成（2026.12.19）**，两套资产已就绪
- 接口计数：不变（**153**）
- 状态：**待执行（阻塞已解除）** —— 2026.12.19 `FX-00` 落地；本包**尚未执行**：`DT_Effects` 仍 3 行、`BPC_Effect.EffectTypeToName` 未补映射、调用点未接

## 目标

把 `E_EffectType` 中已有但尚未使用的两个枚举值接入实际调用点。

## 已核实的现状（2026.12.19 核对，可直接使用，勿再猜）

> 核对当时 `FX-00` 尚未落地（工程内无两套资产）；**同日 `FX-00` 完成后**，下列 ②③④⑤ 仍是现状，① 的枚举顺序不变。本包要做的只有「补行 + 补映射 + 接调用点」。

```text
① E_EffectType 实际 7 个值（读 DisplayNameMap 得实际顺序；**docs/01 旧表漏了 `TrailSlash`，已于 2026.12.19 同步补入**）：
   HitSpark(0) / DeathDissolve(1) / ExecutionBurst(2) / SweepDust(3) /
   TrailSlash(4) / BlockSpark(5) / None(6)
   → 本次只补调用与数据行，**枚举不改**

② DT_Effects 当前只有 3 行：HitSpark / TrailSlash / BlockSpark
   → ExecutionBurst / SweepDust 两行均缺

③ ST_EffectData 实际 4 个字段：EffectAsset / bAttachDefault / bContinuous / LifeSpan
   （`bContinuous` 已于 2026.12.19 同步补入 docs/01，仍以编辑器结构体为准）

④ BPC_Effect 实际查表链（**本包最容易漏的一步**）：
   EffectTypeToName(Map<E_EffectType, Name>) --Map Find--> RowName
     → GetDataTableRowFromName(DT_Effects) → EffectData
     → SpawnSystemAttached / SpawnSystemAtLocation（按 bAttachDefault / bContinuous / LifeSpan）
   ⚠️ 只在 DT_Effects 加行、不在 BPC_Effect 的 EffectTypeToName 里加映射 →
      Map Find 失败，特效**静默不播**（不报错、不日志）

⑤ 工程内无「通用播放特效」动画通知资产（AnimNotify 目录只有 WeaponTrail / DeathToRagdoll /
   GrabLoopStart / AttackWarning / AttackWindow / Telegraph / GrabContact / GrabDamage /
   IFrame / LandCheck / Move / PierceWindow / Cancel / KnockDownLoopStart）
   → SweepDust 采用「调用点直接瞬发」方案（用户 2026.12.19 定），**不新建通知资产**
```

## 操作清单

### 1. 前置（`FX-00` 产出，**已就绪**）

| 枚举值 | Niagara 资产 | 实际路径 | 配套材质 |
| --- | --- | --- | --- |
| `ExecutionBurst` | `NS_ExecutionBurst` | `/Game/Code/VFX/Execution/` | `M_ExecutionBurst`（Unlit + Additive） |
| `SweepDust` | `NS_SweepDust` | `/Game/Code/VFX/Sweep/` | `M_SweepDust`（Unlit + Translucent） |

**接线必须知道的资产约定（`FX-00` 实际产出）：**

```text
① 一次性：Loop Behavior = Once，Loop Duration 0.8s → 播完自结束
   与本包 §2 的 bAttachDefault = false / bContinuous = false / LifeSpan = 0 一致
② bLocalSpace = true，FixedBounds ±100cm；局部 +X = 传播正方向
   → 调用点的 Rotator 有意义（爆发略向 +X 前冲；扬尘扇面沿局部 Y 展开）
③ 不依赖 Socket / Skeletal 采样 → 任意世界位置 SpawnSystemAtLocation 即可
④ 峰值粒子 70（爆发）/ 40（扬尘），均在预算内；编译 UpToDate、0 error
```

> `FX-00` 遗留（**不阻塞本包**）：5 条「GPU 发射器 + 动态边界」Warning（`Calculate Bounds Mode` 仍为 `Dynamic`，建议改 `Fixed`）；`SweepMist` 横向扇面 150cm 压在规格下限。详见 [FX-00 实施结果](FX-00-niagara-assets.md)。

### 2. `DT_Effects` 补行（行名 = 枚举值名，必须完全一致）

| 行名 | EffectAsset | bAttachDefault | bContinuous | LifeSpan |
| --- | --- | --- | --- | --- |
| `ExecutionBurst` | `NS_ExecutionBurst` | false | false | 0 |
| `SweepDust` | `NS_SweepDust` | false | false | 0 |

> `LifeSpan = 0` 表示由资产自定（见 `ST_EffectData` 注释）；两者均为一次性世界瞬发，故 `bAttachDefault = false`、`bContinuous = false`。

### 3. `BPC_Effect` 补 `EffectTypeToName` 映射（**必做，否则静默不播**）

在 `BPC_Effect` 的 `EffectTypeToName`（`Map<E_EffectType, Name>`）末尾追加两条，值名与 DT 行名完全一致：

```text
E_EffectType.ExecutionBurst → ExecutionBurst
E_EffectType.SweepDust      → SweepDust
```

> 现有条目样式（`HitSpark` / `TrailSlash` / `BlockSpark` / `None`）照抄，**具体键值对以编辑器为准**。

### 4. 调用点

#### 4.1 ExecutionBurst —— 处决打击帧（`BPI_Execution.OnGrabDamage` 应用处，**双端各一处**）

链路：`AN_GrabDamage`（`Content/Enemy/Animation/AnimNotify/AN_GrabDamage.uasset`）→ `BPI_Execution.OnGrabDamage()`，由两个组件各实现一份：

| 攻击方 | 实现组件 | 连线要点 |
| --- | --- | --- |
| 玩家（处决 / 背刺） | `BPC_Combat.OnGrabDamage` | 在 `ReceiveExecutionDamage` 结算的**同一打击帧**播放；位置取 `ExecuteTarget`（受方）位置 / Mesh 接触点；朝向 = 攻方 → 受方水平方向 |
| 敌人（投技 / 处决） | `BPC_AttackTrace.OnGrabDamage` | 同上；受方引用沿用该函数内既有的受害者变量（**变量名需在编辑器核对**） |

节点串联（两处结构相同，照抄各自组件里既有的命中火花 `PlayEffectByTransform` 节点）：

```text
执行（与伤害结算同帧）
  → Get Actor Location（受方 Actor）
  → Make Transform(Location, 朝向 Rotator, Scale = 1)
  → BPI_Effect.PlayEffectByTransform(ExecutionBurst, Transform)
  → 接回原有流程（不改变已有守卫 / 单次结算逻辑）
```

- 组件获取：攻方自身 `BPI_CharacterBase.GetEffectComponent`（**取攻方组件还是受方组件二选一，需在编辑器核对并保持一致**；建议取受方，让特效挂在受击者身上，与 HitSpark 的「受击者位置」口径一致）。
- 朝向 Rotator：`Make Rot from X（受方位置 − 攻方位置，仅取水平分量归一化）`。
- **不得**在通知里新增死亡 / RagDoll / 溶解调用（EXEC-02 已把收尾收敛到 `PlayDeadEffect`）。

#### 4.2 SweepDust —— 横扫挥出瞬间（`BPC_AttackTrace` 按招别瞬发，**已定方案**）

- 该组件已持有 `AttackType: E_AttackType`，`PlayHitMontage` / `PlayMontageByID` 是招别已知的播放路径。
- 在 **`AttackType == E_AttackType.Sweep`** 的播放分支里，于挥出瞬间（与 `ANS_Enemy_AttackWindow` 开窗前后的时机对齐，**精确帧需在编辑器核对**）播放：

```text
Branch: AttackType == Sweep
  → 敌人自身 Forward（仅水平）→ 脚前偏移（建议 X ≈ 60~100cm）
  → Get Actor Location + 偏移（Z 取脚部 / 胶囊底部）
  → Make Transform(Location, Forward Rotator, Scale = 1)
  → BPI_Effect.PlayEffectByTransform(SweepDust, Transform)
```

- 只对敌人 `Sweep` 招生效，不影响 `Common` / `Crush` / `Slam`（`Slam` 的地面扬尘是 `docs/16` 登记的另一处表现接入点，**不在本包范围**）。
- 组件获取：`BPI_CharacterBase.GetEffectComponent`（敌人自身）。

## 验收标准

| 场景 | 预期 |
| --- | --- |
| 处决命中帧（玩家发起） | `ExecutionBurst` 在受方身上爆发，同帧伤害结算不变、只结算一次 |
| 敌人投技 / 处决命中帧 | 同上（`BPC_AttackTrace` 实现侧） |
| 横扫挥出 | `SweepDust` 在敌人脚前扬起并随敌人朝向转向；`Common` / `Crush` / `Slam` 不播 |
| 查表链路 | `PlayEffectByTransform` 正常查表播放（行名 + `EffectTypeToName` 两条映射都到位，无静默失败） |
| 生命周期 | 两者均为世界瞬发、不跟随角色，播完自动销毁，无残留 |

## 回报格式

按 `docs/tasks/README.md` 通用格式回报；执行前先确认两套资产仍在约定路径（被改名 / 移动则回报「缺：<资产名>」并停止，不要用现成资产顶替）。

## 已知待核对项（勿猜）

- `BPC_Combat.OnGrabDamage` / `BPC_AttackTrace.OnGrabDamage` 内受害者引用的具体变量名与节点顺序。
- `BPC_AttackTrace` 中 `Sweep` 分支的精确节点（`PlayHitMontage` 还是 `PlayMontageByID`）与「挥出瞬间」帧。
- `BPC_Effect` 的 `SpawnSystem*` 节点 `AutoDestroy` / `PreCullCheck` 实际取值。
- `EffectTypeToName` 现有条目的键值对样式。
