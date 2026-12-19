# TASK FX-00：Niagara 特效资产制作（ExecutionBurst / SweepDust）

- 状态：**已完成（2026.12.19）** —— 资产由 Aura 在编辑器内产出，AI 侧只出规格并做只读核对；实际产出与偏差见文末「实施结果」
- 执行者：用户手动（UE 编辑器 / 美术侧）。AI 只出规格与验收口径，**不创建 / 不编辑任何 `.uasset`**（规范第 10 条）
- 前置：无
- 下游：`FX-01`（接入 `DT_Effects` + `BPC_Effect.EffectTypeToName` + 调用点）
- 接口计数：不变（**153**）—— 本包不涉及任何 BPI 接口、不改 C++、不改枚举 / 结构体

## 目标

产出两套**一次性、世界瞬发**的 Niagara 系统，供既有 `BPI_Effect.PlayEffectByTransform` 查表播放：

| 枚举值 | 资产名 | 用途 |
| --- | --- | --- |
| `E_EffectType.ExecutionBurst` | `NS_ExecutionBurst` | 处决 / 背刺打击帧，在受方身上爆发 |
| `E_EffectType.SweepDust` | `NS_SweepDust` | 敌人 `Sweep` 横扫挥出瞬间，脚前扬尘 |

> 两个枚举值**已存在**（`E_EffectType` 第 2 / 3 位），本包只补资产，**不改枚举**。

## 已核实的现状（2026.12.19 核对，勿再猜）

```text
① 工程内 Niagara 系统共 6 个，无任何爆发 / 尘土类资产：
   Code/Material/Edge/NS_Edge
   Code/VFX/HitImpact/NS_HitImpact_Surface、NS_ImpactBlood
   Code/VFX/Niagara/NS_Dissolve
   Code/VFX/Slash/NS_Slash、NS_WeaponTrail
   → ExecutionBurst / SweepDust 无现成资产，也没有可替代的扬尘 / 爆发资产

② E_EffectType 实际 7 个值（读 DisplayNameMap 得实际顺序）：
   HitSpark(0) / DeathDissolve(1) / ExecutionBurst(2) / SweepDust(3) /
   TrailSlash(4) / BlockSpark(5) / None(6)

③ DT_Effects 当前只有 3 行：HitSpark / TrailSlash / BlockSpark
   （DeathDissolve 无行 —— 溶解走 StartDissolve 直连 NS_Dissolve，不需要行）

④ ST_EffectData 实际 4 个字段：EffectAsset / bAttachDefault / bContinuous / LifeSpan

⑤ BPC_Effect 的查表链：
   EffectTypeToName(Map<E_EffectType, Name>) --Map Find--> RowName
     → GetDataTableRowFromName(DT_Effects) → EffectData
     → SpawnSystemAttached / SpawnSystemAtLocation
   Spawn 节点带 AutoDestroy / AutoActivate / PreCullCheck 等开关（**实际取值需在编辑器核对**）
```

**由此推出两条对本包的硬约束：**

- 系统必须是**一次性**（不循环）—— 世界瞬发靠 `SpawnSystem*` + AutoDestroy 回收，循环系统会永久驻留。
- 系统**不依赖挂接点 / Socket**（`bAttachDefault = false`），因此不要用 Skeletal Mesh 采样 / Socket 位置；全部在系统局部坐标里起。
- 朝向约定：调用方传 `Make Transform(Location, Rotator, 1)`，**系统局部 +X 视为传播正方向**，旋转有意义。

## 资产规格

### A. `NS_ExecutionBurst`（处决爆发）

| 项 | 规格 |
| --- | --- |
| 路径 / 命名 | `Content/Code/VFX/Execution/NS_ExecutionBurst`（与既有 `Code/VFX/<类别>/` 惯例一致） |
| 时长 | 0.5 ~ 0.8s（一次性，播完即结束） |
| 尺寸基准 | **1.0 缩放**下爆发半径约 80 ~ 150cm（覆盖人形上半身）；调参靠系统内部参数，不要求调用方缩放 |
| 朝向 | 局部 +X = 攻方 → 受方方向；中心爆发略向 +X 前冲 |
| 结构建议 | ① 中心爆发：GPU Sprite，`Burst Instantaneous`（Count 30~60，Time 0），Lifetime 0.25~0.4s，径向 outward 300~600cm/s ② 锐利片层（可选，Sprite 或 Mesh，10~20 片）③ 余波淡出（可选，0.5~0.8s，Alpha over life 到 0） |
| 曲线 | Size over Life 前段大后段收；Color/Alpha over Life 末尾归 0（避免硬切） |
| 循环 | **Loop Behavior = Once**，Emitter Loop 关闭；System 保持默认自动销毁 |
| 材质 | `Content/Code/VFX/Execution/M_ExecutionBurst`（Unlit；Additive 或 Translucent 按观感定），贴图优先复用工程内现有资源 |
| 预算 | ≤ 3 个 emitter / 峰值粒子 ≤ 120 |

### B. `NS_SweepDust`（横扫扬尘）

| 项 | 规格 |
| --- | --- |
| 路径 / 命名 | `Content/Code/VFX/Sweep/NS_SweepDust` |
| 时长 | 0.6 ~ 1.0s（一次性） |
| 尺寸基准 | 1.0 缩放下横向扇面 150 ~ 250cm、贴地高 5 ~ 30cm |
| 朝向 | 局部 +X = 敌人前向，扇面沿 **Y 轴**展开；绕 Z 旋转后整片扬尘随之转向 |
| 结构建议 | ① 贴地薄雾：Sprite `Burst Instantaneous`（Count 15~30，Time 0），起点 Z ≈ 5~15cm，沿 ±Y 扇开，Lifetime 0.5~0.8s，Size 40~120，缓慢 outward + 轻微上升 ② 沙砾 / 碎片（可选，Mesh 或 Sprite，受重力下落） |
| 曲线 | Size over Life 先大后收；Alpha over Life 末尾归 0；颜色偏土黄 / 中性灰，便于复用不同地形 |
| 循环 | **Loop Behavior = Once**，Emitter Loop 关闭 |
| 材质 | `Content/Code/VFX/Sweep/M_SweepDust`（Translucent、软边、无光照或 Unlit） |
| 预算 | ≤ 3 个 emitter / 峰值粒子 ≤ 80 |

> 若使用 Marketplace / 第三方资产：**必须复制进上述路径并改名**，不要直接引用外部插件目录（避免路径依赖与后续迁移风险）。

## 操作清单（人在编辑器里执行）

### 1. 建目录与系统

1. 新建文件夹 `Content/Code/VFX/Execution/`、`Content/Code/VFX/Sweep/`。
2. 右键 → FX → Niagara System → 选 **Empty System**（或 Fountain 模板后删多余 emitter）→ 分别命名 `NS_ExecutionBurst`、`NS_SweepDust`。

### 2. Emitter 参数（两套通用）

| 面板 | 设置 |
| --- | --- |
| Emitter State → Life Cycle | `Loop Behavior = Once`；`Loop Duration` 按上表时长；**Loop Count 不做无限循环** |
| Emitter State → Spawn Rate | 不用持续 Spawn Rate，改用 **Spawn Burst Instantaneous**（Time 0，Count 见规格） |
| Initialize Particle | `Lifetime` 按规格；`Color` / `Sprite Size` 按观感 |
| Add Velocity | 径向 outward + 少量向上；速度范围见规格 |
| Scale Color / Scale Sprite Size by Life | 曲线收尾，Alpha 末尾归 0 |
| Renderer | Sprite（默认）或 Mesh（碎片层）；材质指向上面新建的 `M_*` |

### 3. 自检（保存前）

1. 在 Niagara 预览窗口播放：**播一次即停**，不循环、不残留。
2. 把预览的旋转拖到 90°：确认特效朝向跟随（局部 +X 为前向的约定成立）。
3. 预览的缩放设 1.0：确认尺寸落在规格区间（处决爆发覆盖上半身、扬尘横向约 2m）。
4. 保存两者 + 两个材质。

### 4. 交付

- 回报资产完整路径清单（`/Game/Code/VFX/...` 形式），FX-01 按此回填 `DT_Effects` 与 `EffectTypeToName`。

## 验收标准

| 场景 | 预期 |
| --- | --- |
| 系统预览 | 播放一次即结束，无循环、无拖尾残留 |
| 尺寸（1.0 缩放） | 处决爆发半径 ≈ 80~150cm；扬尘横向 ≈ 150~250cm 且贴地 |
| 朝向 | 系统局部 +X 为传播正方向；旋转后方向随之变化 |
| 挂接依赖 | 不依赖 Socket / Skeletal 采样（可在任意世界位置独立生成） |
| 预算 | 峰值粒子数在规格内；`stat Niagara` 无异常 spike |
| 命名 / 路径 | 与本文完全一致（FX-01 按名查表，改名前必须回报） |

## 回报格式

```text
完成：FX-00
改动资产：NS_ExecutionBurst（<路径>）、NS_SweepDust（<路径>）、材质 <列表>
接口数变化：无（153 → 153）
未完成/偏差：<逐条列出，没有写「无」>
预览验证结果：<按验收清单逐条勾选>
```

> 本包**不做**：`DT_Effects` 补行、`BPC_Effect.EffectTypeToName` 补映射、调用点连线 —— 全部属 `FX-01`。

---

## 实施结果（2026.12.19）

> 上文「已核实的现状」是**开工前**的核对快照；实施后工程内 Niagara 系统由 6 个变为 8 个（新增两套）。

**新增且仅新增 4 个资产（路径与命名与本包完全一致，`FX-01` 可直接按名查表）：**

| 资产 | 路径 | 关键设置 |
| --- | --- | --- |
| `NS_ExecutionBurst` | `/Game/Code/VFX/Execution/` | 3 个 GPU Sprite 发射器（`ExecutionAfterglow` / `BurstCore` / `BurstShards`）；峰值 12+42+16 = 70 粒子（规格 ≤120） |
| `M_ExecutionBurst` | `/Game/Code/VFX/Execution/` | `MSM_Unlit` + `Additive`；贴图复用 `/Game/Code/Textures/Realistic_VFX_Textures/T_Impact_Flare` |
| `NS_SweepDust` | `/Game/Code/VFX/Sweep/` | 2 个 GPU Sprite 发射器（`SweepMist` / `SweepGrit`）；峰值 24+16 = 40 粒子（规格 ≤80） |
| `M_SweepDust` | `/Game/Code/VFX/Sweep/` | `MSM_Unlit` + `Translucent`；贴图复用 `/Game/Code/Textures/Infinity_VFX_Texture/Smoke/T_smokeSingle_01` |

**两系统共同项**：`Loop Behavior = Once`、`Loop Duration` 0.8s、`bLocalSpace = true`、`FixedBounds` ±100cm；不依赖 Socket / Skeletal 采样，可在任意世界位置独立 `SpawnSystemAtLocation`；只引用工程内贴图，**无插件 / Marketplace 路径**；编译状态 `UpToDate`、0 error。

**分系统参数：**

- `NS_ExecutionBurst`：径向 outward 360~500cm/s + 前冲 50/55/28cm/s（局部 +X = 前向）；`BurstCore` 尺寸 26~46、Lifetime 0.28~0.37；`ExecutionAfterglow` 尺寸 80~130、Lifetime 0.55~0.72（余波淡出）。
- `NS_SweepDust`：`SweepMist` 用 `BoxLocation` 24×150×10、Z 偏移 10cm（贴地扇面沿局部 Y 展开）；`SweepGrit` 另加 `GravityForce` −280cm/s²。

**与本包规格的偏差 / 遗留（未修）：**

| 项 | 说明 |
| --- | --- |
| Warning | 5 条「GPU 发射器 + 动态边界」Warning：`Calculate Bounds Mode` 仍为 `Dynamic`（建议在发射器 Bounds 改为 `Fixed`，`FixedBounds` 已填） |
| 尺寸 | `SweepMist` 横向扇面 150cm，**压在规格下限**（150~250cm）；如需更宽再调 `BoxLocation` 的 Y |
| 验收 | 预览 / PIE 逐条勾选记录未留档，按「未执行」处理，不臆造结果 |

**受保护资产未改动（开工前后 SHA256 一致，git 亦显示未修改）**：`DT_Effects`（仍 3 行）/ `E_EffectType`（仍 7 值）/ `ST_EffectData` / `BPC_Effect`。**不新增接口，接口数保持 153。**

```text
完成：FX-00
改动资产：NS_ExecutionBurst、NS_SweepDust、M_ExecutionBurst、M_SweepDust（4 个，路径见上表）
接口数变化：无（153 → 153）
未完成/偏差：5 条动态边界 Warning；SweepMist 扇面 150cm 压规格下限；PIE 逐条验收未留档
预览验证结果：未留档（按「未执行」处理）
```
