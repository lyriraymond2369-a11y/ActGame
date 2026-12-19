# 16，AI 招式扩展设计方案（DESIGN-ATK-EXPAND）

> 任务包：`docs/tasks/DESIGN-ATK-EXPAND.md`。本文只做设计，**不改蓝图资产、不改接口、不改分发器**。
> **审核结论（2026.12.13）**：`ATK-01` 已完成，`ATK-02` 待立项。下文三招是设计起点，不是当前资产清单。第 6 节为原始决策记录，第 7、8 节为原分工；后续以本节审核意见及 README 规范第 10 条为准。未执行 PIE。
>
> **实施结论（2026.12.14，ATK-02 已落地）：** 第 5 招 `Slam` 已完成，`BTD_TargetOffAngle` 与 `BTT_FocusOnTarget` 均以 **C++** 实现并入库（`Source/ActProject/AI/`），`BTS_UpdateAIState` 移除每帧 `InterpSpeed` 转向（转向重构）。**与本文原设计的偏差见第 0 节「实施结果」**——实际类名、判定参数、蒙太奇名与本文初稿不同，以实际落地与 README 历史行为准。无新增接口，接口数保持 150。

## 0，Slam 立项审核

**待拍板（建议，不代表已批准）**

> **实施结果（2026.12.14）：本节建议已全部落地，以下为实际采用口径。** ① 触发角度保留「水平夹角严格大于 60°」，在选招瞬间采样；② 沿用 Crush 优先，分支顺序 `Crush → Slam → Sweep → Common`；③ 采用原 3A 单窗口方案（`BPC_AttackTrace` 加 Slam 全向判定），不走 3B 双段兜底。

| 项 | 本文初稿 | 实际落地（2026.12.14） |
| --- | --- | --- |
| 侧后判定 | 蓝图 `BTD_TargetOffAngle`，点积 `dot < 0.5` | **C++ `UBTDecorator_TargetOffAngle`**，角度 `> AngleThreshold`（默认 60°，等价 dot<0.5） |
| 自身获取 | `OwnerComp.GetOwner()` 当 Character | **`GetAIOwner()` → `GetPawn()`**（已按本节纠偏要求改） |
| 基类 | `UBTDecorator` + 手写 `TargetActorKey` | **`UBTDecorator_BlackboardBase`** + `GetSelectedBlackboardKey()`（与试点类同构） |
| 蒙太奇 | `Montage_Enemy_Slam` | **`Montage_E_G_Slam`**（`Content/Enemy/Animation/Montage/Slam/`） |
| 转向 | 未涉及 | **转向重构**：`BTS_UpdateAIState` 移除每帧 `InterpSpeed` 转向，改为攻击分支前置 C++ `UBTT_FocusOnTarget`；**Slam 分支不放该任务** |

> ⚠️ 任务包 `docs/tasks/ATK-02-slam-implement.md` 第 D 节的示例代码是初稿（`UBTD_TargetOffAngle` / `UBTDecorator` / `GetOwner()` / `TargetActorKey`），**与实际入库代码不一致**，以 `Source/ActProject/AI/BTD_TargetOffAngle.h` 为准。

1. **触发角度**：建议保留水平夹角严格大于 60°，让侧移也有风险。若只惩罚穿身，可收窄到大于 90°。在选招瞬间采样，不追溯历史；实测需记录敌人转向是否已把目标转回正面。
2. **同时满足格挡与绕背条件**：建议沿用 Crush 优先，避免改变已落地的选招顺序。代价是侧后方举盾时可能选到正面招；若希望优先惩罚绕背，则需改为 Slam 优先。两招均可用、仅一招可用、两招均冷却分别验收。
3. **范围与预警**：建议采用原 3A 单窗口方案，按双方中心水平距离 ≤250 cm 收口，环外不受击。先用等半径占位环验证，正式特效和音效后补；无环形提示只验逻辑，不验可读性。

**实施前须纠正的偏差（不属于本包实施范围）**

- `ATK-02` D 示例将行为树组件 Owner 当成 Character，常见 AIController 持有行为树时会一直返回 false。C++ 装饰器应经【引擎 API】`GetAIOwner()` → `GetPawn()` 取自身；自身或目标无效、水平向量退化时返回 false，两个水平向量均归一化。只读 `TargetActor`，不写 BTS 或黑板，不需反射。既有 Crush 不重建。
- `ATK-02` 的“执行层无需改动”仅适用于开窗、结算和收尾。按 F 节，Slam 必须有独立的候选目标判定；方盒角点和碰撞体边缘都可能越过预警环。按上述建议，先筛候选，再校验水平半径，垂直容差及遮挡规则需在编辑器核对。沿用敌我过滤、单窗口按目标去重和原伤害链。`LaunchEnemy` 是向量，不能承诺固定数值必然推出圈外。
- 预警以命中帧倒推至少 0.5 s，不能固定从 25% 开始（0.6 s 前摇只剩 0.45 s）。用调试环核对正侧、斜角、背后 249/250/251 cm；选招后再移出圈验证落空，同一目标连续重叠只结算一次。选招距离不等于 Crush 实际命中距离。
- 新逻辑优先 C++；用户手动配置 BT、蒙太奇、数据表及必要的蓝图接入，不要求 unreal-mcp。通知名称、已有去重范围及实际 BT 绑定需在编辑器核对。不新增接口、分发器或黑板键。

### 原方案基线

> 依据的现状（已核对文档）：三招 `Sweep`（≤125，慢横扫）/ `Common1` / `Common2`（125~350，Common 族随机）；`E_AttackType` 现值 `Common` / `Sweep` / `Lunge`（`Lunge` 只有枚举、无数据行）；选招在 BT Selector 分支 + `BTT_EnemyAttack` 内部随机；BTS 总距离阈值 350；`ST_AttackData` 已有 `DamageRate` / `PoiseDdamageRate` / `HitStop` / `LaunchEnemy` / `MoveSpeed` 等字段；受击判定在 `BPC_Attribute.ReceiveDamage`（破韧 → `BreakPoise`，架势归零 → `BreakPosture`）；格挡 CD 0.4s、破防蒙太奇 0.7s（合计约 1.1s 惩罚窗口）。
>
> **核心原则：每招解决一种玩家行为，不以招数多寡为准。**

---

## 1，新增招式清单

本次提出 **2 招**（互为独立的行为针对，可分批实施）：

| # | 招式 | `E_AttackType` 新值 | 针对玩家行为 | 玩家应有的正确应对 | 与现有三招的差异 |
| --- | --- | --- | --- | --- | --- |
| 1 | 破防重击 | `Crush` | **长时间站立格挡（龟壳流）** | 看到预警后**撤出距离或闪避**，不能硬吃格挡 | 现有三招格挡即安全（只掉 Poise/架势），Crush 直接打穿格挡 |
| 2 | 环身震地 | `Slam` | **贴身绕背 / 乱滚穿身** | 不能靠「走到背后」白嫖，需拉开 >250 或精准 i-frame | Sweep/Common 都是正面判定，Slam 是 360° 环身判定 |

### 1.1 招式一：破防重击 `Crush`

**目的：** 当前格挡体系过强——普通格挡只受损耗、完美格挡免伤还清 CD，玩家没有任何理由主动离开格挡。`Crush` 让「原地举盾」变成高风险行为，把玩家的防御从「按住」变成「看预警决策」。

**选招条件（全部满足才选）：**

```
① 目标玩家当前 ActionState == Guard        ← 经既有接口读取，见第 2 节
② 2D 距离 ≤ 200                            ← 比 Sweep（125）略远，比 Common 近
③ 本招自身冷却完成（BT Cooldown 装饰器，建议 6s 起调）
④ 常规攻击门槛不变：令牌到手 + 全局攻击 CD 完成 + 目标非 Exec
```

**不做随机**：这是条件招，玩家一举盾就应能被读出意图，确定性比随机权重更利于玩家学习（随机混合只出现在 Common 族）。

**窗口与数据（调参起点，数值以 `Common1` 现状为基准按比例给）：**

| 项 | 建议值 | 说明 |
| --- | --- | --- |
| 前摇 | 0.75~0.9s | 比 Common2（0.35s）明显慢，但 ≤ Sweep（0.85s）上限；**慢在伤害不在蓄力花活**，前摇即预警段 |
| 预警通知 | `ANS_AttackWarning` 覆盖前摇 30%~100% | 终点与攻击窗口开启帧对齐（红光灭 = 该防了） |
| 攻击窗口 | 单段，约 0.15s | 1 次 `ANS_Enemy_AttackWindow`；不做多段（多段会触发多次破韧判定，收益失控） |
| DamageRate | 0.8~0.9 | 血量伤害不是重点，**破防才是重点**，压低直伤避免「破防=半条命」 |
| PoiseDdamageRate | **2.0~2.5** | 核心数值：目标是在玩家 1~2 次格挡内把 Poise 扣到 0 → `BreakPoise` → `GuardBreak`（约 1.1s 惩罚） |
| 架势伤害（BasePostureDamage） | 沿用敌人 `GetPostureAttack` 现值的 1~1.5 倍 | ⚠️ 现结构体**没有**架势倍率字段，见「需拍板选项 2」；若维持现状，Crush 威胁走破韧线（`HitHeavy`）而非 `KnockDown` |
| HitStop | 0.08~0.1 | 明显重于 Common，轻于击倒级别 |
| LaunchEnemy | 小后退（如 (0, -150, 0) 量级） | 破防后把玩家推出贴身距离，制造「重新进入」节奏 |
| 位移 | 原地，或 `ANS_Move` ＜50cm 前踏一步 | 前摇中缓慢前压可接受，**不允许大位移**（否则前摇可读性被距离变化破坏） |

**设计要求（防滥强）：**

```
① 完美格挡仍然有效：完美窗口内格挡 Crush → 免伤 + 清 CD + 反击窗口照旧
   → 招式惩罚的是「被动举盾」，奖励「主动接刀」，不破坏既有的完美格挡博弈
② 被普通格挡时：伤害 ×(1−GuardDamageReduction)、削轫 ×GuardPoiseScale 后扣
   → 是否破韧完全由 PoiseDdamageRate 与玩家当前 Poise 余量决定，不用特殊分支
③ 背面格挡不生效：玩家绕背举盾 → 走规则④全额伤害（与现有判定一致）
④ 敌人前摇期间被玩家抢先命中 → 正常被打断（HitLight）——现状如此，本招不做霸体
```

**动画/通知需求：**

```
Montage_Enemy_Crush（命名需在编辑器核对现有敌人 Montage 规范）
  ├─ ANS_AttackWarning    前摇 30%~100%
  ├─ ANS_Enemy_AttackWindow 击中帧单窗口
  └─（可选）ANS_WeaponTrail / 特效：下劈刀光
音效：重挥（风声压低 + 起手闷响） + 命中破防音（可先复用 PlayHitFeedback 的 BreakPoise 分支现成反馈，不新做）
```

### 1.2 招式二：环身震地 `Slam`

**目的：** 现有三招全是正面 Box Trace，玩家最优解是「贴身后闪避穿过敌人 → 背后安全输出」，且未来背刺（DESIGN-BACKSTAB）会进一步强化绕背收益。`Slam` 用 360° 环身判定让「无脑穿身」付出代价，要求玩家穿越后必须拉开距离，而不是贴背站桩。

**选招条件（全部满足才选）：**

```
① 目标相对敌人朝向处于侧后方：dot(敌人 Forward, 指向目标方向) < 0.5（约 >60°），BTS 写入黑板
② 2D 距离 ≤ 250（环身判定半径）
③ 本招自身冷却完成（BT Cooldown 装饰器，建议 8s 起调）
④ 常规攻击门槛不变（同上）
```

**不做随机**：角度条件本身就是筛子——玩家站正面永远看不到这招，只有穿身/绕背触发，行为对应清晰。

**窗口与数据：**

| 项 | 建议值 | 说明 |
| --- | --- | --- |
| 前摇 | 0.6~0.7s | 环身招必须比 `Crush` 快，否则玩家穿身后有充足时间脱离，招不成招 |
| 预警通知 | `ANS_AttackWarning` 覆盖前摇 25%~100% + 地面环形预警特效（见资产需求） | 360° 招式**必须有环形可读信号**，只靠角色红光不够 |
| 攻击窗口 | 单段，约 0.15~0.2s，**判定放在转身动作后段** | 给玩家「已穿身也要立刻翻滚」的反应窗口 |
| DamageRate | 0.8~1.0 | 穿身惩罚应疼，但低于必杀级 |
| PoiseDdamageRate | 1.0~1.3 | 不主打破韧，主打「不能贴身站着」 |
| HitStop | 0.07~0.09 | |
| LaunchEnemy | 全向外推（如 200 量级） | 命中即把玩家推出 250 环，强制距离重置 |
| 位移 | 原地；或命中瞬间小幅后撤 30~50cm | 震地下砸反冲，表现向 |

**判定实现（⚠️ 需在编辑器核对）：**

```
现有攻击判定是 ANS_Enemy_AttackWindow → BPC_AttackTrace Box Trace，Extent 取角色 HitBox 半尺寸，
正前方偏移、中心点按朝向旋转（以编辑器现状为准）。
Slam 要求「中心 = 敌人自身位置、Extent 全向覆盖 ≥250」。
两个候选实现（见「需拍板选项 3」）：
  A. BPC_AttackTrace 加分支：Slam 行用偏移=0 的全向 Box（或 Sphere Trace）
  B. 不改组件：用两次前后 ANS_Enemy_AttackWindow + Montage 中途转身覆盖 360°（靠两段正面判定拼环身）
     → 缺点：两段判定 = 两次 ReceiveDamage 结算，需依赖「同一次攻击只结算一次」的既有防重逻辑与否，风险较高
推荐 A；B 仅为「不动执行组件」的兜底。
```

**动画/通知需求：**

```
Montage_Enemy_Slam
  ├─ ANS_AttackWarning       前摇 25%~100%
  ├─ ANS_Enemy_AttackWindow  后段单窗口
  └─（可选）ANS_Move：命中瞬间小幅后撤
特效：地面环形预警（可用 Decal / Niagara） + 命中扬尘（复用 E_EffectType.SweepDust；资产 `NS_SweepDust` 已由 `FX-00` 于 2026.12.19 落地，`DT_Effects` 行与调用点仍待 `FX-01`）
音效：起跳/起手闷响 + 下砸地面撞击（可参考 MS_Knockdown_Impact 的地面层，不强制新建）
```

### 1.3 完成标准（验收口径）

```
以「玩家面对每招的应对是否不同」为准：
□ 面对 Crush：站立格挡 = 挨破防惩罚（约 1.1s）；正确解 = 撤出 200 或 i-frame 闪避 / 完美格挡反制
□ 面对 Slam ：贴身绕背 = 挨环身打；正确解 = 拉开 >250 或精准闪避
□ 面对 Sweep/Common：应对不变（格挡可稳吃小招、观察后反击）
→ 若实际体验中「格挡吃 Crush」「贴背吃 Slam」都不疼，或玩家用同一种反应同时化解全部招式，则设计失败，回到数值层调整
```

---

## 2，选招逻辑改动

**架构不变：BTS 决策写黑板 → BT Selector 分支 → BTT_EnemyAttack 执行（按行名播放）。不改 `BPC_AttackTrace` 选招职责。**

### 2.1 玩家状态条件：自定义 BTD 只读查询（已拍板，替代黑板方案）

> **2026-12-13 修订（用户拍板）：** 初稿方案是「BTS 读玩家状态 → 写黑板布尔」。实际执行时用户否决：① 单状态判断不值得进黑板；② `BTS_UpdateAIState` 资产已庞大，不再加改动。改为**新建自定义装饰器 `BTD_TargetGuarding`**——BT 分支直接消费，BTS 保持零改动。本节的权限依据：权限表允许 BTD 读黑板（`TargetActor`）与走接口查询，且 BTD 只读不写，不违背分层。
>
> **实施结论（2026.12.13，ATK-01）：** BTD 方案已落地 —— `BTD_TargetGuarding` 按本节链路建成并接入 `BT_EnemyBase` Crush 分支；**BTS 零改动、黑板零新增**，无新接口（总数保持 150）。
>
> **实施结论（2026.12.14，ATK-02）：** 侧后方条件按本节预告做成 **C++ 装饰器 `UBTDecorator_TargetOffAngle`**（`Source/ActProject/AI/BTD_TargetOffAngle.h`，继承 `UBTDecorator_BlackboardBase`，角度阈值默认 60°），**不占用 BTS、不写黑板、无反射**。但 BTS 并非零改动——为让侧后判定生效，`BTS_UpdateAIState` 的每帧 `InterpSpeed` 转向被移除，转向改为攻击分支前置 C++ 任务 `UBTT_FocusOnTarget`（见下文「转向重构」）。无新接口，接口数保持 150。

```
BTD_TargetGuarding（BTDecorator_BlueprintBase，Content/Enemy/AI/Decorator/）
  PerformConditionCheckAI
    ├─ 读黑板 TargetActor（只读）
    ├─ 无效 / 非 BPI_Player → false
    └─ BPI_Player.GetActionStateComponent → Cast To BPI_ActionState
       → GetActionState() == Guard ? true : false
```

> 判定只有这一处，不写黑板、不改 AI 状态；Observer Aborts = None（纯条件）。
> Slam 的「侧后方」条件已做成 C++ 装饰器 `UBTDecorator_TargetOffAngle`（角度计算放在装饰器内部），不占用 BTS。

### 2.2 BT Selector 分支顺序（`BT_EnemyBase`）

> **实施现状（2026.12.14）：** 下列顺序已落地为 `Crush → Slam → Sweep → Common`。实际分支比本节初稿多一步 **`BTT_FocusOnTarget` 前置对准**（转向重构产物）：需要正面对敌的分支放，**Slam 分支不放**。

```
Selector（攻击相关分支重排，其余不动）
├─【不变】AIState == Dead 等受控/死亡分支
├─【新增】Crush 分支
│    BTD：BTD_TargetGuarding（自定义装饰器，见 2.1）
│    BTD：Distance ≤ 200（沿用现有距离条件写法，非观察者）
│    BTD：Cooldown 6s（BT 内建 Cooldown 装饰器，需在编辑器核对节点名）
│    ├─ BTT_FocusOnTarget（前置显式对准，2026.12.14 新增）
│    └─ BTT_EnemyAttack(Crush)
├─【新增】Slam 分支
│    BTD：UBTDecorator_TargetOffAngle（C++ 装饰器，> 60° 判侧后）
│    BTD：Distance ≤ 250
│    BTD：Cooldown 8s
│    ⚠ 不放 BTT_FocusOnTarget —— 保留侧后判定窗口
│    └─ BTT_EnemyAttack(Slam)
├─【不变】Sweep 分支（≤125，正面）
└─【不变】Common 分支（125~350，BTT 内部随机取行）
```

**判定要点：**

```
① Crush 分支放在 Sweep 之前：格挡中的玩家在 125 内也应吃破防招，而不是被 Sweep 小刀刮
② Slam 分支放在 Sweep 之前：绕背时 Sweep 的正面判定本来也打不到，先给 Slam 机会
③ 冷却全部用 BT 内建 Cooldown 装饰器：不占黑板、不占接口、不跨帧状态变量
④ BTT_EnemyAttack 仅增加「按行名直出」的调用（本就有 RowName 入参），不改随机逻辑
⑤ 令牌 / Attack CD / Exec 检查全部复用 BTS 既有闸门，不分叉
⑥ 转向不再是 BTS 每帧行为：需要正面对敌的分支前置 BTT_FocusOnTarget，Slam 分支不放（2026.12.14）
```

### 2.3 权重与冷却

| 招 | 选择方式 | 冷却（起调） | 说明 |
| --- | --- | --- | --- |
| `Crush` | 条件确定性 | 6s | 冷却期内玩家举盾 → 回落 Sweep/Common，避免「一举盾必挨重击」的被迫感 |
| `Slam` | 条件确定性 | 8s | 冷却期内绕背 → 回落 Chase 转向 / Common |

> 暂不引入权重表。若实测出现「玩家绕背后永远只吃 Slam」「格挡时 Crush 频率过高/过低」，再讨论把冷却改权重（记录在需拍板选项 5）。

### 2.4 转向重构（2026.12.14 新增，原设计未覆盖）

**问题**：本文初稿假设「BTS 零改动」即可落地 Slam。但 `BTS_UpdateAIState` 自 2026.12.8 巡航链路起每帧用 `InterpSpeed` 平滑转向，会在进攻击前强制把敌人面向目标 —— 导致 `TargetOffAngle` **永远判不出侧后方，`Slam` 永不触发**。

**方案**：把转向从「BTS 每帧隐式行为」改为「BT 里可显式摆放的一步」。

| 项 | 位置 | 说明 |
| --- | --- | --- |
| 移除 | `BTS_UpdateAIState` | 每帧 `InterpSpeed` 转向 |
| 新增 | `UBTT_FocusOnTarget`（`Source/ActProject/AI/BTT_FocusOnTarget.h`） | 逐帧 `RInterpConstantTo` 对准黑板目标；带 `YawTolerance` 容差与 `MaxDuration` 超时兜底；只读不写 |

**摆放规则**：需要正面对敌的招式（Crush / Sweep / Common）攻击前先跑本任务；**360° 的 Slam 不放**，否则侧后判定窗口被自己转掉。

**取舍**：Slam 因此拿到判定窗口，代价是追击（Chase）途中敌人不再自动转向目标。追击转身是否需补偿，属实测项。

---

## 3，`E_AttackType` / `DT_EnemyAttacks` 变更

> 任务包原文写 `DT_AttackData`，实为笔误：敌人攻击表是 **`DT_EnemyAttacks`**（行结构 `ST_AttackData`）；玩家表 `DT_Attacks` 不动。

### 3.1 枚举（`Code/Enum/E_AttackType`，追加末尾，禁止插中间）

| 现有序 | 值 | 说明 |
| --- | --- | --- |
| 0 | Common | 不变 |
| 1 | Sweep | 不变 |
| 2 | Lunge | 不变（仍为空枚举值，无数据行；本设计不动） |
| 3 | **Crush** | 新增，追加末尾（2026.12.13 已落地） |
| 4 | **Slam** | 新增，追加末尾（2026.12.14 已落地） |

> **现状（2026.12.14）：共 5 值，`Slam` 已追加。实际序列需在编辑器核对**（`Code/Enum/E_AttackType`）。

### 3.2 `DT_EnemyAttacks` 新增两行

| 列 | Crush | Slam |
| --- | --- | --- |
| AttackType | Crush | Slam |
| Montage | Montage_Enemy_Crush | Montage_Enemy_Slam |

> ⚠️ **实际蒙太奇名（2026.12.14）**：落地资产为 `Montage_E_G_Slam`（`Content/Enemy/Animation/Montage/Slam/`），**不是本文初稿的 `Montage_Enemy_Slam`**；Crush 同理为 `Montage_E_G_Crush`。表中数值均为调参起点，**以编辑器实际数据为准**。
| SectionStart | 按蒙太奇定 | 按蒙太奇定 |
| Next | 空 | 空 |
| CancelStart | 0（敌人不走取消窗口） | 0 |
| DamageRate | 0.8~0.9 | 0.8~1.0 |
| PoiseDdamageRate | 2.0~2.5 | 1.0~1.3 |
| HitStop | 0.08~0.1 | 0.07~0.09 |
| LaunchEnemy | 小后退 | 全向外推（200 量级） |
| LaunchSelf | 0 | 0 |
| MotionSelf | 0（或轻微前压） | 0（可选后撤见 1.2） |
| CanUseInAir / PlayGravity / MoveSpeed / MoveFriction / bLockPelvisZ | 默认值（不做代码位移） | 同左 |
| ID | Crush | Slam |

> 所有数值为调参起点，**以 `Common1` / `Sweep` 现行值为基数按比例调**，以编辑器实际数据为准。

### 3.3 明确的「不改」清单

```
✗ 不新增任何 BPI 接口（接口数保持 150）
✗ 不改任何事件分发器签名
✗ 不改 ST_AttackData 字段（除非拍板选项 2 选择「追加 PostureDamageRate」）
✗ 不改 E_HitOutCome / E_AIState / E_EffectType（扬尘复用 SweepDust）
✗ 不改玩家侧任何资产
```

---

## 4，资产需求

### 4.1 必需（缺任一项该招不可实施）

| 资产 | 类型 | 说明 |
| --- | --- | --- |
| `Montage_Enemy_Crush` | Montage | 前摇 0.75~0.9s + 单段判定；挂 `ANS_AttackWarning` / `ANS_Enemy_AttackWindow` |
| `Montage_Enemy_Slam` | Montage | 前摇 0.6~0.7s + 后段单段判定；同上两个通知 |
| `DT_EnemyAttacks` 两行 | 数据行 | 见 3.2 |
| `E_AttackType` 两个值 | 枚举 | 见 3.1 |
| BT 两个分支 + Cooldown 装饰器 | BT 资产 | 见 2.2 |

### 4.2 表现层（可先用占位，不阻塞功能验收）

| 资产 | 用途 | 备注 |
| --- | --- | --- |
| 环形地面预警（Decal / Niagara） | Slam 可读性 | 360° 招式没有环形信号会显得「莫名其妙挨打」 |
| 破防/下砸命中音效 | 两招打击感 | 破防可按现有 `PlayHitFeedback` 的 `BreakPoise` 分支反馈凑合；新音效属打磨项 |
| 扬尘特效（SweepDust 行） | Slam 命中地面 | `E_EffectType.SweepDust` 枚举已在，`NS_SweepDust` 资产已由 `FX-00` 落地（2026.12.19），`DT_Effects` 行与调用点仍待 `FX-01`；本设计只登记依赖，不抢 FX-01 范围 |

### 4.3 动画师需知

```
① ANS_AttackWarning 只放敌人攻击 Montage（既有规则），且终点对齐判定帧
② Crush 前摇中身体重心必须持续朝向玩家（BTS 的 InterpSpeed 转向照常工作）
③ Slam 的「转身下砸」动作本身承担 360° 可读性 —— 判定放转身后段，动画与判定帧必须对齐后再进 PIE
```

---

## 5，验证方式（结合判定框调试）

**调试开关：** `BPC_AttackTrace.bShowAttackTraceDebug`（PIE 内临时开启，蓝/红/绿三色可视 + 命中点球）。

| # | 场景 | 预期 |
| --- | --- | --- |
| 1 | 玩家正面持续举盾不动，距离 ≤200 | 冷却好后敌人出 `Crush`；1~2 次格挡内 Poise 归零 → `GuardBreak` → 玩家约 1.1s 惩罚 |
| 2 | 同上，但玩家在预警内完美格挡 | 免伤 + 清格挡 CD + 反击窗口照旧；**不破韧、不掉架势**（完美分支在 `TakeDamage` 之前返回） |
| 3 | 玩家举盾但距离 250~350 | 不出 Crush，回落 Common 族（格挡受击 `BlockHit` 反馈照旧） |
| 4 | 玩家从正面贴近并闪避穿过敌人站到背后（距离 ≤250） | 敌人出 `Slam`，调试框显示**全向覆盖**，背后命中结算一次伤害（不重复结算） |
| 5 | 玩家站正面 ≤250 不绕背 | 永不出 Slam；Sweep/Common 行为与现状完全一致 |
| 6 | 玩家穿身后立刻拉开 >250 | Slam 仍会放出（前摇已启动）但判定落空 → 证明「拉开距离」是有效应对 |
| 7 | 玩家处于 `Exec`（处决演出中） | BTS 既有 Exec 检查照旧拦截，一拳不出（EXEC-01 不回归） |
| 8 | 令牌名额已满 | 两招都进不了 Attack（闸门在 BTS，不变） |
| 9 | Crush 前摇期间玩家抢先命中敌人 | 敌人正常被打断（HitLight），无霸体（现状语义） |
| 10 | 冷却验证 | Crush 6s / Slam 8s 内不重复；冷却结束条件再次满足时恢复出招 |
| 11 | 玩家远处站桩（>350） | Chase 行为不变 |
| 12 | 玩家死亡瞬间 / 敌人死亡瞬间 | 无残留 Timer / 状态（两招不引入任何新 Timer，天然满足） |

**回归重点：** 三件既有验收不得退化 —— ① 普通人打中敌人照常 `AI_HandleHit` + Chase；② 玩家 `Exec` 期间不出招；③ 处决结束自动恢复决策（EXEC-01 三条）。

---

## 6，需用户拍板的选项（编号）

| # | 选项 | 内容 | 建议 |
| --- | --- | --- | --- |
| 1 | 范围 | A. 先只做 `Crush`，跑通验收后再做 `Slam`（推荐）；B. 两招一起做 | **A**：两招共享的改动（BTS 读状态、分支骨架）在 A 里已全部体现，B 只是翻倍工作量与调参面 |
| 2 | Crush 的破防方式 | A. 仅破韧（`BreakPoise` → `HitHeavy + GuardBreak`，纯 `PoiseDdamageRate`，**不动结构体**，推荐）；B. 追加 `ST_AttackData.PostureDamageRate` 字段让 Crush 威胁 `BreakPosture → KnockDown`（结构体变更，`DT_Attacks` / `DT_EnemyAttacks` 行数据有丢失风险，须先备份 + 逐行抽查，参照 RENAME-01 的教训） | **A**：破韧惩罚已有 ~1.1s，足够建立威慑；B 可作为数值调完仍不够疼时的后续强化 |
| 3 | Slam 判定实现 | A. `BPC_AttackTrace` 加 Slam 分支，偏移=0 全向 Box / Sphere（推荐）；B. 双 `ANS_Enemy_AttackWindow` + Montage 转身拼 360°（不动组件但双段结算风险高） | **A**；无论选哪个都要先在编辑器核对现有 Box Trace 的中心偏移/Extent 构造再动手 |
| 4 | 前摇霸体 | A. 不做霸体（现状，可被玩家打断，推荐）；B. 前摇后半段加「不可打断」机制（需新机制/接口：现有只有 `SetInvincible`，直接复用会免伤，不可接受） | **A**：霸体是独立系统（受击感知、反馈、UI 全要配合），不该混进招式包里 |
| 5 | 选招节奏 | A. 纯条件 + BT 冷却（推荐）；B. 条件 + 权重随机 + 冷却 | **A**；权重在实测出现「频率异常」后再引入，避免黑盒调参 |
| 6 | 表现层资产 | A. 本轮先用占位（复用现有命中反馈，Slam 扬尘挂 FX-01），推荐；B. 本轮就做环形预警与新音效 | **A**：功能验收不依赖表现资产，表现放到打磨阶段 |

---

## 7，分阶段实施建议（先加 1 招跑通再扩）

```
Phase 0 — 准备（无代码风险）
  ├─ 备份 DT_EnemyAttacks（编辑器内复制资产）
  ├─ E_AttackType 追加 Crush / Slam（末尾）
  ├─ 建两个 Montage 占位（有判定帧即可，动画质量后补）
  ├─ 新建目录 Enemy/AI/Decorator/，建 BTD_TargetGuarding / BTD_TargetOffAngle 蓝图骨架
  └─ 验收：所有既有攻击正常播放（含 Common 族随机），无枚举错位

Phase 1 — Crush 全链路（核心包）✅ 已完成（2026.12.13，ATK-01 落地）
  ├─ BTD_TargetGuarding：读黑板 TargetActor → BPI_Player → GetActionStateComponent
  │   → Cast To BPI_ActionState → GetActionState() == Guard（只读，不写）
  ├─ BT：Crush 分支（BTD_TargetGuarding + 200 距离 + Cooldown 6s + RowName="Crush"）
  ├─ DT_EnemyAttacks：Crush 行（调 PoiseDdamageRate 2.0~2.5）
  └─ 验收：第 5 节 #1/#2/#3/#7/#8/#9/#10 全过 + 回归三条（BTS 零改动）

Phase 2 — Slam 全链路 ✅ 已完成（2026.12.14，ATK-02 落地）
  ├─ 侧后判定：C++ UBTDecorator_TargetOffAngle（角度 > 60°，只读）—— 非蓝图骨架
  ├─ 转向重构：BTS 移除每帧 InterpSpeed 转向；新增 C++ UBTT_FocusOnTarget
  │   （正面对敌分支前置，Slam 分支不放）
  ├─ BT：Slam 分支（TargetOffAngle + 250 距离 + Cooldown 8s + RowName="Slam"）
  ├─ 360° 判定：按拍板选项 3A 在 BPC_AttackTrace 加全向判定（构造需在编辑器核对）
  ├─ DT_EnemyAttacks：Slam 行（数值以编辑器为准）
  └─ 验收：第 5 节 #4/#5/#6 + 全节回归

Phase 3 — 打磨与文档同步 ◐ 进行中（2026.12.14 文档已同步，数值与表现待打磨）
  ├─ 数值互调（Crush 疼度 / Slam 半径 / 冷却），确认「每招应对不同」
  ├─ 表现资产接入（环形预警、音效、SweepDust 扬尘随 FX-01）
  └─ 文档同步 ✅：README 历史行已补；docs/01 枚举表 +Slam（5 值）；
     docs/03 选招流程 + 转向重构章节；docs/12 校对项 ⑰；docs/00 C++ 类清单；
     docs/tasks/README 状态；本文第 0 / 2 / 3 / 7 节
```

**风险与红线提醒：**

```
① 枚举只追加末尾（现已到 Lunge，Crush/Slam 排其后）
② 玩家状态 / 角度条件只放 BTD，只读不写；BTS 保持零改动（拍板修订）
   ⚠ 2026.12.14 例外：转向重构改动了 BTS（移除每帧 InterpSpeed 转向），属为 Slam 落地所需的必要改动
③ 自定义 BTD 用 PerformConditionCheckAI，Observer Aborts = None（纯条件，不打断分支）
   ⚠ C++ 装饰器 UBTDecorator_TargetOffAngle 继承 UBTDecorator_BlackboardBase，不走蓝图 PerformConditionCheckAI
④ Cooldown 用 BT 内建装饰器，禁止在组件里加 SetTimer 做招式冷却（跨组件状态分叉）
⑤ Slam 的双段结算风险：若选拍板选项 3B，必须先确认「一次攻击多次命中只结算一次」的既有防重是否覆盖敌侧
   → 实际采用 3A（单窗口全向判定），未走 3B
⑥ 与 DESIGN-BACKSTAB 联动：背刺系统给「绕背」加收益，Slam 给「绕背」加风险，
   两者同时实施前需对齐——背刺判定窗口与 Slam 冷却互相可见，避免出现「背刺永远无法完成」
```

---

## 8，执行者分工建议

| 阶段 | 执行者 | 理由 |
| --- | --- | --- |
| Phase 0（枚举/黑板/占位 Montage/DT 行） | DeepSeek | 机械执行，任务包化 |
| Phase 1~2（BTS/BT 逻辑） | DeepSeek（按本设计逐条连线）+ Composer 复核 | 逻辑已在本文化成节点级描述，无设计判断 |
| Phase 3（数值打磨/表现） | Composer + 用户 PIE 手调 | 手感项 |

> 回报口径：`接口数变化：150 → 150（无变化）`；资产清单见第 4 节。
