# EnemyBase（敌人角色基类）

> 本文件是模块文档。项目总导航、规范与历史见 [README.md](../README.md)。

## 3，EnemyBase（敌人角色基类）（继承于 CharacterBase）

| 组件名             | 组件用途      |
| --------------- | --------- |
| BPC_AI          | 敌人 AI 控制  |
| BPC_AttackTrace | 敌人攻击执行层：播放攻击蒙太奇、开关攻击窗口、修改 Blackboard 参数；不负责行为树选招与战斗决策 |
| BPC_Attribute   | 复用 CharacterBase 的属性组件 |

### 0）敌人 vs 玩家：两套**有意分开**的攻击执行结构

**⚠️ 敌人不挂 `BPC_Combat`。** 攻击的「决策」与「执行」边界如下，勿混用：

| 环节 | 玩家 | 敌人 |
| --- | --- | --- |
| 选招/选目标决策 | `BPC_Combat`（玩家攻击入口与连招链） | BT / BTS / BTT |
| 攻击执行 | `BPC_Combat`（`EnterHit` 等） | `BPC_AttackTrace` |
| 攻击判定窗口 | `ANS_AttackWindow → OnAttackWindow` | `ANS_AttackWindow → OnAttackWindow`（同一通知，作用在 `BPC_AttackTrace`） |
| 受击处理 | `EnterHit` | `PlayHitMontage` |
| 战斗反馈 | `BPI_CombatFeedBack.PlayHitFeedback` | 同左（`BPC_CombatFeedBack`） |

**⚠️ 定性：** `BPC_AttackTrace` 是敌人的「montage 播放器 + Blackboard 写入器」——**不承担选招逻辑**；决策全部在行为树（BTS/BTT）。它与 `BPC_Combat` 只在「开攻击窗口 / 播放攻击 montage」这一点上重叠。

> 若以后想把这些重叠逻辑抽公共函数，可以；现在故意分开：`BPC_Combat` 需适配玩家输入与连招链，`BPC_AttackTrace` 需适配 BT 与 Blackboard，强行合并会生出两套依赖。

### 1）EnemyBase 类接口方法

#### （1）BPI_EnemyBase

| 方法名                     | 输入  | 输出                  | 作用                     |
| ----------------------- | --- | ------------------- | ---------------------- |
| GetAttackTraceComponent | /   | BPC_AttackTrace 对象引用 | 获取 BPC_AttackTrace      |
| GetAIComponent          | /   | BPC_AI 对象引用          | 获取 BPC_AI               |
| GetPatrolRoute          | /   | BP_PatrolRoute 对象引用  | 获取本实例指定的巡逻路线（`BP_EnemyBase.PatrolRoute` 为 Instance Editable） |

> `GetMesh`、`GetHitBox`、`GetEnemyAttributeComponent` **已全部上收到** `BPI_CharacterBase`（属性统一走 `GetAttributeComponent`），敌人侧不再各自声明。

#### （2）BPI_AttackTrace

| 方法名            | 输入                                    | 输出   | 作用                    |
| -------------- | ------------------------------------- | ---- | --------------------- |
| OnAttackWindow | bool                                  | /    | 开关攻击窗口                |
| AttackByType   | E_AttackType，FName（RowName）                          | /    | 根据攻击类型发动攻击            |
| PlayHitMontage | E_AIState（受击等级），E_HitDirection（受击方向） | bool | 查蒙太奇表并播放敌人的受击蒙太奇      |
| OnGrabContact  | /                                     | /    | 投技接触帧（由 `AN` 经接口触发，**占位**） |
| OnGrabLoopStarted | /                                  | /    | 投技蒙太奇进入 Loop 段的通知（由 `AN` 触发），启动躺地/演出计时器 |
| OnKnockDownLoopStarted | /                              | /    | 敌人倒地 Montage 进入 Loop 段的通知（由 `AN` 触发），启动倒地计时器 |
| PlayEnemyKnockDown      | /                              | /    | 播放敌人专用倒地 Montage，不带返回值（使用 `PlayMontage`）          |
| PlayEnemyDeath | E_DeathType | / | 按 `DeathType` 播放敌人死亡蒙太奇。**2026.12.19 起**：`E_DeathType.Execution` 的死亡动画绑定置空，处决死亡不参与正常死亡动画分派，也不再依赖行为树每帧轮询去播死亡蒙太奇；Ragdoll 由两端通用通知 `AN_DeathToRagdoll`（`Code/AnimNotify/`）切 `BPI_CharacterBase.StartRagdoll`，收尾统一走 `BPI_CharacterBase.PlayDeadEffect`（守卫 `IsDead` → 死亡特效 → 定时销毁 Actor）。`BPC_AI` / `BT_EnemyBase` / `BTT_PlayEnemyDeath` 的死亡分支已随之调整，节点细节以编辑器为准 |

> **函数数：8**（2026.12.19 起；原 9）。原 `BPI_AttackTrace.OnGrabDamage()` **已移除**，打击帧伤害统一走 `BPI_Execution.OnGrabDamage()`（`BPC_AttackTrace` 与 `BPC_Combat` 双端实现），`AN_GrabDamage` 不再按 Owner 分叉到两个接口。敌人侧 `BPC_AttackTrace` 同时是 `BPI_Execution` 的实现方（`CanBeGrabbed` / `PlayExecutionVictim` / `JumpExecutionToEnd` / `HandleExecutionCompleted` / `OnGrabDamage`），见 [docs/02 · BPI_Execution](02-player.md)。

> **命中特效（攻击方分流）**：敌人攻击命中后，`BPC_AttackTrace` 按目标 `BPI_Attribute.ReceiveDamage` 的返回值分流，经 `BPI_Effect.PlayEffectByTransform` 在命中点瞬发：完美闪避 / 无敌帧不播、`Blocked` → `BlockSpark`、其余 → `HitSpark`；`FTransform` 由 `Make Transform(ImpactPoint, ImpactNormal→Rotator)` 构造。玩家侧同理由 `BPC_Combat` 处理。

#### （3）BPI_AI

| 方法名                     | 输入                             | 输出        | 作用                        |
| ----------------------- | ------------------------------ | --------- | ------------------------- |
| AI_GetCurrentTarget     | /                              | Actor     | 获取当前锁定的对象                 |
| AI_GetAIState           | /                              | E_AIState | 获取当前 AI 状态                |
| AI_SetState             | E_AIState（NewState）            | /         | 普通状态写入，内部转 `ApplyState`。**决策层确认后调用** |
| AI_TryEnterState        | E_AIState（NewState）            | bool      | 带优先级闸门的状态进入，返回是否进入。**受击 / 死亡走这个** |
| AI_ReturnToInitialState | /                              | /         | 动作结束后回流：有目标 → `Chase`，无目标 → `Idle` |
| AI_IsAlive              | /                              | bool      | 角色当前是否活着                  |
| AI_HandleSight          | Actor，bool（bSensed）           | /         | 处理**视觉**感知的进入/丢失。**只维护感知池，不改状态** |
| AI_HandleHearing        | Actor，bool（bSensed）           | /         | 处理**听觉**感知的进入/丢失，记录听见时刻进 `HeardActors`，供 `PickTarget` 选时间最近的目标。**只维护感知池，不改状态** |
| AI_HandleHit            | Actor（AttackerActor）          | /         | 记录受击来源：写入 `HitTarget` 并刷新 `HitTargetTime`（受击记忆，与听觉同构）。**只维护目标记忆，不改状态** |
| AI_GetHitStamp          | /                              | int       | 取当前受击戳，供表现层读取             |
| AI_ConsumeHit           | int（Stamp）                    | bool      | 表现层回写已消费的戳，返回是否已全部消费完     |
| AI_GetPatrolRoute       | /                              | PatrolRoute 对象引用（`BP_PatrolRoute`），bool（bLoop） | 取当前巡逻路线与是否循环。路线来源为 `BP_EnemyBase.PatrolRoute` |
| AI_HandlePatrolIndex    | int（NewIndex）                 | /         | 写入当前巡逻点索引 `PatrolIndex`；由 `BTT_UpdatePatrolPoint` 调用，用于按索引取点刷新 `InterestPoint` |
| AI_ClearPatrolIndex     | /                              | /         | 清空当前巡逻索引 `PatrolIndex` |

> **`AI_SetState` 是内部 `ApplyState` 的薄包装** —— 真正写状态的是 `ApplyState`（写 `CurrentState`、同步 `Blackboard.AIState`、处理受击幂等、执行状态副作用）。
>
> **`AI_SetState` 绕过优先级** —— 何时可调由调用方负责。受击、死亡一律走 `AI_TryEnterState`。
>
> **已移除的旧接口**：`AI_AddPerceivedActor` / `AI_RemovePerceivedActor` / `AI_RefreshTarget` / `HandleDamageApplied` 转为内部方法；`AI_ResetAIState` 已删除（无引用）；旧名 `AI_SetAIState` 已改为 `AI_SetState`。
>
> ⚠️ 二进制里仍能搜到 `AI_SetAIState` 等旧名，是 Name Table 残留，以编辑器「我的蓝图 → 函数」面板为准（见遗留问题 ⑦）。

### 2）EnemyBase 数据类型

#### （1）EnemyBase 枚举

##### 一，E_AIState

| 枚举值       | 枚举含义    |
| --------- | ------- |
| Idle      | 站立（待机）  |
| Chase     | 追击      |
| Attack    | 攻击      |
| HitLight  | 轻受击（受控） |
| HitHeavy  | 重受击（受控） |
| KnockDown | 倒地（受控）  |
| Dead      | 死亡（受控）  |

**优先级与受控标记（与 [敌人受击状态机](07-enemy-hit.md) 的 `AIStateProperty` 同源）：**

```
4  Dead        受控，终态
3  KnockDown   受控
2  HitHeavy    受控
1  HitLight    受控
0  Idle / Chase / Attack   非受控，优先级一律为 0
```

> `AI_TryEnterState` 按这张表判断能否进入；`AI_SetState` 绕过优先级（调用方负责时机）。
>
> **⭐ `Attack` 不会被 `Chase` 覆盖，靠的不是优先级** —— 而是 `BTS_UpdateAIState` 在 Attack 期间直接 Return（见下节）。非受控状态优先级都是 0，本来就拦不住彼此。

##### 二，E_Team（已移至 [CharacterBase 数据类型](01-character-base.md)）

**E_Team 属于 CharacterBase 层：阵营是所有角色的固有属性，与敌人无关。见上文的 CharacterBase 枚举。**

##### 三，E_SenseType（感知类型）

> 资产：`Enemy/Enum/E_SenseType`。`AIC_EnemyBase` 的 `On Target Perception Updated` 用它区分感知来源。

| 枚举值     | 枚举含义 |
| ------- | ---- |
| None    | 无感知  |
| Sight   | 视觉   |
| Hearing | 听觉   |

**分流：`Sight` → `AI_HandleSight`，`Hearing` → `AI_HandleHearing`（视觉分支在前、听觉在后）。**

---

> 敌人运行导图 → [运行导图 · 敌人](11-run-maps.md)
> 受击状态机 → [敌人受击状态机](07-enemy-hit.md)

---

### 3）AI 分层与职责约定

**层序（越靠上权限越大，只允许上层往下写）：**

```
BPC_AttackTrace     执行攻击 / 结束攻击 / 归还令牌 / 通知动作结束
        ↓
BT · BTS / BTD / BTT   BTS 决策，BTD 只读，BTT 只执行
        ↓
BPC_AI              状态存储 + 优先级仲裁 + 感知 / 目标 / 距离数据
        ↓
Blackboard          共享数据，所有组件都能读
```

**⭐ 核心：`BPC_AI` 不决策，只仲裁 —— 形态与 `BPC_ActionState` 一致。**

#### 黑板读写权限

| 模块 | 读 | 写 | 改 AI 状态 |
| --- | --- | --- | --- |
| `BPC_AI` | ✅ | ✅ 维护自己的数据（`TargetActor` / `DisToTarget` / `AIState`） | 提供接口 |
| `BTS` | ✅ | ✅ 决策数据 | 调 `AI_SetState` |
| `BTD` | ✅ | ❌ | ❌ |
| `BTT` | ✅ | ❌ | ❌ |
| `BPC_AttackTrace` | ✅ | ❌ | 只通过接口通知 |

**⚠️ `Blackboard.AIState` 只能由 `ApplyState` 内部同步，任何人都不得直接写 —— 否则 `CurrentState` 和黑板会分叉，且极难发现。**

#### 状态接口分工

| 触发源 | 场景 | 用哪个 |
| --- | --- | --- |
| `BTS` | `Idle → Chase`、`Chase → Idle`、`Chase → Attack` | `AI_SetState`（绕过优先级，时机由 BTS 保证） |
| `BPC_Attribute` | 任何 → `HitLight` / `HitHeavy` / `KnockDown` | `AI_TryEnterState` |
| `BPC_Attribute` | 任何 → `Dead` | `AI_TryEnterState`（`Dead` 也必须走优先级判定） |
| `BPC_AttackTrace` | 动作结束回流 | `AI_ReturnToInitialState` |

**规律：计划内的正常转换走 `AI_SetState`；外部突发事件走 `AI_TryEnterState`。**

#### `BPC_AI` 的 Tick 只做三件事

```
Tick
├─【1】UpdatePerception()   剔除失效 / 死亡 / 非敌对 / 自己
├─【2】RefreshTarget()      粘性选目标 → 同步 BB.TargetActor
└─【3】UpdateDistances()    算 2D 距离 → 同步 BB.DisToTarget
```

**三条实现要点：**

```
① UpdatePerception 先收集 BadActors 再统一 Remove（不在遍历中删）
② RefreshTarget 是「粘性」的：当前目标仍有效就不换，否则两个近距离目标会让敌人每帧抖动
③ 黑板只在值真的变化时才写（尤其 TargetActor），否则装饰器每帧被无谓触发
```

**⚠️ `UpdatePerception` 不做距离剔除** —— 视野范围由感知系统负责，两处都判会导致每帧反复增删。距离判断属于 `RefreshTarget` 的「选谁」，不属于「谁还在」。

**⚠️ 不要给 `BB.DisToTarget` 加黑板观察者** —— 它每帧都变。需要距离条件时用布尔键（如 `bInAttackRange`），只在跨阈值时写。

#### 感知：视觉 / 听觉与 `PickTarget` 优先级

**感知来源由 `AIC_EnemyBase` 配置（Sight + Hearing，`Detect Enemies Only`），`On Target Perception Updated` 按 `E_SenseType` 分流：`Sight` → `AI_HandleSight`，`Hearing` → `AI_HandleHearing`（视觉分支在前、听觉在后）。**

```
AI_HandleSight(Target, Sensed)    → 维护视觉感知池
AI_HandleHearing(Target, Sensed)  → 记录 / 清除 HeardActors 中的听见时刻
```

**`BPC_AI` 感知记忆数据：**

```
HeardActors   Map<Actor, Float>   听见过的 Actor → 最近一次听见的时间戳
HeardMemory   Float              听觉记忆过期时长（超时即从 HeardActors 清理）
HitTarget     Actor              最近一次受击来源
HitTargetTime Float              最近一次受击的时间戳
HitMemory     Float              受击记忆过期时长（默认 5s）
```

**`PickTarget` / `RefreshTarget` 优先级：受击（带记忆） > 视觉（最近） > 听觉（时间最近）**

```
① 受击层：HitTarget 在 HitMemory 内有效 → 直接选 HitTarget（最高优先级）；过期后清空
② 视觉层：从视觉感知池取「最近」的敌人
③ 听觉层：从 HeardActors 取「时间最近」的敌人；选前先按 HeardMemory 清理过期项
各层按各自记忆时长自动过期清理；当前目标仍有效则保持（粘性），避免每帧抖动
```

**受击来源接入：`BPC_Combat` 命中后经 `BPI_EnemyBase.GetAIComponent` → `BPI_AI.AI_HandleHit(玩家)` 通知。仅玩家攻击敌人触发，敌人攻击玩家不触发。受击后敌人由 Chase 朝向自然面向玩家，不单独做转身逻辑。**

> ⚠️ 2026.12.14 转向重构后需复核：原先「受击后由 Chase 朝向自然面向玩家」依赖 `BTS_UpdateAIState` 的每帧 `InterpSpeed` 转向，该逻辑已移除（改为攻击分支前置 `UBTT_FocusOnTarget`）。**受击后是否仍会自动面向玩家，需在编辑器实测确认**；若不再转向，属预期外回归，应补回追击段转向而非恢复 BTS 每帧转向（否则 Slam 侧后判定会再次失效）。

**玩家侧发声：`BP_Player` 处于 `Locomotion` 且速度达标时 `Report Noise Event`（Loudness 0.5 / MaxRange 1200 / Tag "Footstep"），奔跑脚步即可引怪。**

#### `BTS_UpdateAIState` 决策流程

**资产：`Enemy/AI/Service/BTS_UpdateAIState`，挂在 `BT_EnemyBase` 的 Root 上，每帧执行。**

```
① 当前是受控状态（HitLight / HitHeavy / KnockDown / Dead）→ 直接 Return
② 当前是 Attack → 直接 Return                  ← 攻击期间完全不决策
③ TargetActor 无效 → 仅当当前是 Chase 才回初始态
④ 距离 > AttackRange → 需要时转 Chase
⑤ 距离够 + 冷却完成 + 令牌到手 + 目标非处决状态 → AI_SetState(Attack)
     目标实现 BPI_Player？
       → GetActionStateComponent → Cast To BPI_ActionState
       → GetActionState() == Exec → 跳过 Attack，保持 Chase
```

**⭐ ② 是修掉「攻击中丢失目标导致状态错乱」的关键：攻击期间 BTS 闭嘴，等 `BPC_AttackTrace` 结束回流。**

**⭐ ③ 的「仅当当前是 Chase」不能放宽成「任何状态 + 无目标 → Idle」—— 那会打断攻击、受击、倒地。**

**⭐ ⑤ 的处决检查只挡 `Exec` 一个值（EXEC-01）：玩家处决演出期间无敌且锁输入，敌人不应对其出招；Guard / Dodge 等可应对状态不拦。目标有效性不重复判断——③ 已拦过；查询全程走接口消息，不 Cast `BPC_ActionState` 具体类；处决结束后 BTS 下一帧自然恢复攻击决策。**

**⚠️ BTS 是**唯一**做普通状态决策的地方。它只调 `AI_SetState`，不写 `Blackboard.AIState`，也不执行任何行为。**

#### 攻击选招（BT Selector）

**选招在 BT 分支 + `BTT_EnemyAttack`（按 `DT_EnemyAttacks` 行名播放），BTS 只发 `AI_SetState(Attack)`，不参与选招。**

**分支顺序（`BT_EnemyBase` Selector，自上而下，2026.12.14 起）：**

```
① Crush 分支 —— 破防重击，专打「龟壳格挡」
   ├─ BTD_TargetGuarding（自定义 BTD，只读）：玩家 ActionState == Guard？
   │     读黑板 TargetActor → 实现 BPI_Player →【接口】GetActionStateComponent
   │     → Cast To BPI_ActionState →【接口】GetActionState() == Guard
   │     不写黑板、不改 AI 状态；Observer Aborts = None（纯条件，不打断分支）
   ├─ 距离 ≤200
   ├─ Cooldown 6s（BT 内建装饰器，不在组件里做计时）
   ├─ BTT_FocusOnTarget（前置显式对准，见「转向重构」）
   └─ → BTT_EnemyAttack(RowName="Crush")
② Slam 分支 —— 环身震地，专打「贴背站桩」（2026.12.14 新增）
   ├─ BTD_TargetOffAngle（C++ 装饰器 UBTDecorator_TargetOffAngle，只读）：
   │     读黑板 TargetActor → GetAIOwner() → GetPawn() 取自身
   │     → 自身 Forward 与指向目标方向各取水平分量归一化 → 夹角 > AngleThreshold（默认 60°）
   │     自身 / 目标 / 黑板 / 键名任一无效，或目标即自身、指向向量退化 → 返回 false
   │     只读不写、无黑板键、无反射
   ├─ 距离 ≤250（环身判定半径）
   ├─ Cooldown 8s（BT 内建装饰器）
   ├─ ⚠ 不放 BTT_FocusOnTarget —— 保留「玩家已绕到侧后方」的判定窗口
   └─ → BTT_EnemyAttack(RowName="Slam")
③ Sweep / Common 族分支（原有顺序不变）
```

**自定义 BTD 目录**：`Enemy/AI/Decorator/`（蓝图版 `BTD_TargetGuarding`）。`BTD_TargetOffAngle` 为 C++ 类，位于 `Source/ActProject/AI/BTD_TargetOffAngle.h`。权限依据：黑板读写权限表允许 BTD 读黑板（`TargetActor`），BTD 行原本就是「只读 ✅ / 写 ❌」，本表不变。**两招的选招条件都不占用 BTS。**

**`DT_EnemyAttacks` 的 Crush 行要点**：`DamageRate`≈0.85（伤害不高）、**`PoiseDdamageRate` 2.0~2.5（高削轫，专打穿格挡）**、`HitStop`≈0.09、原地无位移。

**`DT_EnemyAttacks` 的 Slam 行要点**：数值以编辑器为准；设计上 `DamageRate` 0.8~1.0、`PoiseDdamageRate` 1.0~1.3（不主打破韧）、`HitStop` 0.07~0.09、`LaunchEnemy` 全向外推。

**Slam 的全向判定（`BPC_AttackTrace`）**：命中中心 = 敌人自身位置（开窗偏移=0），判定体全向覆盖 ≥250 半径；只在 Slam 行生效，不影响 Crush / Sweep / Common；同一次攻击多个重叠命中只结算一次（复用既有防重）。**构造需在编辑器核对。**

**破防链零新代码**：高削轫 → 格挡扣轫 → `BreakPoise` → `HandleGuardBreak`（约 1.1s 惩罚）；完美格挡 Crush 仍免伤 + 清 CD + 反击窗口。冷却期内回落 Sweep / Common，原有选招行为不变；`BPC_AttackTrace` 执行层除 Slam 全向判定外零改动（通知开窗、还令牌、回流全部复用）。

#### 转向重构（2026.12.14）

**背景**：`BTS_UpdateAIState` 原本每帧用 `InterpSpeed` 平滑转向。该逻辑会在进攻击前强制把敌人面向目标，导致 `BTD_TargetOffAngle` **永远判不出侧后方、`Slam` 永不触发**。

**改法**：转向从 BTS 移除，改为攻击分支里可显式摆放的一步。

| 项 | 位置 | 说明 |
| --- | --- | --- |
| 移除 | `BTS_UpdateAIState` | 每帧 `InterpSpeed` 转向（原 2026.12.8 巡航链路引入） |
| 新增 | `UBTT_FocusOnTarget`（C++，`Source/ActProject/AI/BTT_FocusOnTarget.h`） | 逐帧 `RInterpConstantTo` 把自身旋转对准黑板目标 |

**`UBTT_FocusOnTarget` 行为**：

```
ExecuteTask  取 GetAIOwner() → GetPawn() 自身；读黑板目标键（编辑器选定，通常 TargetActor）
             自身 / 目标 / 黑板 / 键名无效，或目标即自身 → Failed
             已对准（DeltaYaw ≤ YawTolerance）→ 直接 Succeeded；否则 InProgress
TickTask     逐帧按 RotationSpeedDegPerSec 旋转（≤0 则单帧吸附）；
             进入 YawTolerance 或 ElapsedTime ≥ MaxDuration → Succeeded（超时也成功，避免卡死）
             中途自身 / 目标失效 → Failed
             同步 SetControlRotation，保持控制器朝向一致
AbortTask    → Aborted
```

**可调参数（BT 节点面板）**：`RotationSpeedDegPerSec`（默认 360）、`YawTolerance`（默认 5°）、`MaxDuration`（默认 2s）。**只读黑板，不写黑板、不写 AI 状态。**

**摆放规则**：需要正面对敌的招式（Crush / Sweep / Common）在攻击前先跑本任务；**360° 的 Slam 不放**，否则侧后判定窗口被自己转掉。

> ⚠️ 副作用：移除 BTS 每帧转向后，**追击（Chase）过程中敌人不再自动转向目标**——原先「受击后由 Chase 朝向自然面向玩家」依赖的正是这段逻辑。追击转身是否需要另行补偿，需在编辑器实测确认。

#### 攻击时序

```
BTS 拿到令牌 → AI_SetState(Attack)
    → BTD 选中 Attack 分支 → BTT_EnemyAttack 调 AttackTrace.AttackByType
    → 攻击期间玩家离开视野：TargetActor 被清，但 BTS 在 Attack 直接 Return，攻击照常播完
    → 蒙太奇结束：AttackTrace 先 RemoveToken，再 AI_ReturnToInitialState
        → 有目标 → Chase，无目标 → Idle
```

**⚠️ 顺序必须是「先还令牌，再回初始状态」。反过来的话，回到 Chase 后 BTS 可能立刻判定可再次攻击，但旧令牌还没释放，状态与资源不同步。**

#### 令牌归属

```
申请   BTS（进入 Attack 之前）—— 申请失败就停在 Chase，不进入 Attack
归还   BPC_AttackTrace（回合结束时）
兜底   BP_GameState · Tick（无效引用 / IsCharacterDead / 持有超时）
```

**⚠️ 不要让 BTT 申请令牌** —— 若 AI 状态已进 `Attack` 而令牌申请失败，BTT 回退但没人结束攻击，会把 AI 卡在 `Attack`。

---

#### 巡航系统

**Idle 状态下的巡逻链路。决策仍在行为树，`BPC_AI` 只负责存路线与索引。**

**路线资产：**

| 资产 | 位置 | 说明 |
| --- | --- | --- |
| `BP_PatrolRoute` | `Code/Actors/PatrolRoute` | 有序巡逻点（SceneComponent 数组），编辑器内可配 |
| `BPI_PatrolRoute` | `Code/Actors/PatrolRoute` | `GetPatrolPoint(Index)` → 点组件 + 是否有效；`GetPatrolPointCount()` → 点数 |

**挂接：** `BP_EnemyBase.PatrolRoute` 为 Instance Editable，逐实例在关卡里指定路线；`BPI_EnemyBase.GetPatrolRoute()` 取回给 AI 层。

**黑板键与组件变量：**

| 位置 | 名称 | 类型 / 作用 |
| --- | --- | --- |
| 黑板 | `InterestPoint` | Vector，`BTTask_MoveTo` 的目标点 |
| 黑板 | `PatrolIndex` | Integer，当前巡逻点索引 |
| `BPC_AI` | `PatrolRoute` / `PatrolIndex` / `PatrolDirection` | 路线引用、当前索引、行进方向 |

**行为树子树：** `BT_EB_Patrol`（`Enemy/AI/BehaviourTree/SubTree`）+ 任务 `BTT_UpdatePatrolPoint`（`Enemy/AI/Task`）。

```
BT_EB_Patrol
└─ BTT_UpdatePatrolPoint   调 AI_GetPatrolRoute + AI_HandlePatrolIndex
                          按索引取点 → 写 InterestPoint
   → BTTask_MoveTo        走向 InterestPoint
   → BTTask_Wait          到点停留
   → 循环下一个点
```

**中断规则：** 感知到目标或受击即中断巡航；目标丢失回到 Idle 后，从当前 `PatrolIndex` 续巡（不重置回第一个点）。

**速度分层：** `BPI_Motor.SetMoveSpeed` 设 `MaxWalkSpeed`；`BP_EnemyBase` 控制巡航与追击两档速度。

> ⚠️ 2026.12.14 转向重构后，本节原记的「`BTS_UpdateAIState` 用 `InterpSpeed` 平滑转向，避免刷速度时朝向突变」**已不成立** —— 该每帧转向已从 BTS 移除，改为攻击分支前置 `UBTT_FocusOnTarget` 显式对准（见上文「转向重构」）。速度分层本身不变；巡航 / 追击途中是否仍需转向补偿，需在编辑器实测确认。

---

