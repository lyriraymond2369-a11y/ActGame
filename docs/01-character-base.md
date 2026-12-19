# CharacterBase（角色基类）

> 本文件是模块文档。项目总导航、规范与历史见 [README.md](../README.md)。

## 1，CharacterBase（角色基类）

| 组件名                | 组件用途      |
| ------------------ | --------- |
| BPC_Attribute      | 角色属性      |
| BPC_CombatFeedBack | 角色攻击音效、顿帧；将战斗反馈路由到玩家镜头 |
| BPC_Motor          | 角色运动层控制   |
| BPC_Effect         | 角色特效层：按 `E_EffectType` 查 `DT_Effects` 生成并管理特效生命周期 |

### 1）CharacterBase 类接口方法

#### （1）BPI_CharacterBase

| 方法名                        | 输入                           | 输出                         | 作用                       |
| -------------------------- | ---------------------------- | -------------------------- | ------------------------ |
| GetAttributeComponent      | /                            | BPC_Attribute 对象引用         | 获取角色的 BPC_Attribute      |
| GetCombatFeedbackComponent | /                            | BPC_CombatFeedBack 对象引用    | 获取角色的 BPC_CombatFeedBack |
| GetMotorComponent          | /                            | BPC_Motor 对象引用             | 获取角色的 BPC_Motor          |
| GetEffectComponent         | /                            | BPC_Effect 对象引用            | 获取角色的 BPC_Effect（特效层）。**2026.12.19 起确认为 `BPI_CharacterBase` 接口函数**（此前文档标为待确认） |
| GetMotionWarpingComponent  | /                            | MotionWarping 组件引用          | 获取角色的动作扭曲组件（处决/投技对齐用） |
| GetCharacterMovement       | /                            | CharacterMovementComponent | 获取角色的移动组件                |
| GetMeshComponent           | /                            | SkeletalMeshComponent      | 获取角色的骨骼网格体组件             |
| GetHitBoxComponent         | /                            | BoxComponent               | 获取角色的受击盒                 |
| GetCapsuleComponent        | /                            | CapsuleComponent           | 获取角色的胶囊体组件（冲刺斩穿刺窗口调整物理通道使用） |
| GetWeapon                  | /                            | BP_WeaponBase 对象引用         | 获取角色当前武器                 |
| ApplyImpulse               | Vector3，XYOverride，ZOverride | /                          | 按状态计算当前应施加的冲量            |
| IsCharacterDead            | /                            | bool                       | 角色是否死亡。**内部即返回 `BPI_Attribute.IsDead`**，只是为 GameState 等全局层提供便捷入口（与 `IsDead` 同源） |
| IsHostile                  | Actor（Other）                 | bool                       | 判断 Other 是否为敌对。**对方未实现本接口 / 同队 → false**。在 `BP_Player` 与 `BP_EnemyBase` 各实现一份 |
| StartRagdoll               | /                            | /                          | **2026.12.19 新增**。把角色 Mesh 切到 Ragdoll 物理模拟；由两端通用通知 `AN_DeathToRagdoll`（`Code/AnimNotify/`）在确认 `IsCharacterDead` 后调用。签名以编辑器面板为准 |
| PlayDeadEffect             | /                            | /                          | **2026.12.19 新增**。死亡收尾统一入口：守卫 `IsDead`（非致死的投技 / 普通演出空跑），播放死亡特效并按定时销毁角色蓝图（玩家与敌人两端相同）。由 `AN_DeathToRagdoll` 通知链调用，**不再新增专用通知**。签名与定时时长以编辑器面板为准 |

> **这里是全部「取组件 / 取引用」的唯一入口。**
> `BPI_Player` 与 `BPI_EnemyBase` 不再重复声明 `GetMesh` / `GetHitBox` / `GetWeapon` / `GetAttributeComponent`，写蓝图时统一从基类接口取。

> **函数数：15**（2026.12.19 起；此前 12）。新增 `GetEffectComponent` / `StartRagdoll` / `PlayDeadEffect`，已按编辑器「我的蓝图 → 函数」面板核实。

#### （2）BPI_Attribute

| 方法名              | 输入                                   | 输出                     | 作用                                              |
| ---------------- | ------------------------------------ | ---------------------- | ----------------------------------------------- |
| GetAttack        | /                                    | float（Attack）          | 获取角色的攻击值（包括武器基础加成）                              |
| GetDefense       | /                                    | float（Defenses，0~1）    | 获取角色减伤                                          |
| GetPoiseAttack   | /                                    | float（PoiseAttack）     | 获取角色的削轫值（包括武器基础加成）                              |
| GetTeam          | /                                    | E_Team                  | 获取阵营。`Neutral` / `Player` / `Enemy`，用于敌我判定         |
| AddBonus         | float（AttackDelta）                   | /                      | 添加武器加成                                          |
| IsDead           | /                                    | bool（Dead）             | 角色是否死亡                                          |
| TakeDamage       | float（BaseDamage），float（PoiseDamage），float（PostureDamage） | bool（bIsBroken），bool（bPostureBroken） | **纯执行器**：只扣血/韧/架势并返回两个布尔，不做任何减免或倍率计算。最终数值全在 `ReceiveDamage` 里算好传入 |
| ReceiveDamage    | ST_AttackData，float，Vector3（攻击者位置），Vector3（HitPoint），float（BasePoiseDamage），float（BasePostureDamage） | E_HitOutCome，bool，bool，bool | 完整受击判定：攻击数据、基础伤害、攻击者位置、击中点、基础削轫、基础架势伤害 → 受击类型、是否完美格挡、**是否破韧**、是否完美闪避 |
| GetPostureAttack | /                                    | float（PostureAttack）   | 获取角色的架势攻击力（含武器加成），由攻击方在调用 `ReceiveDamage` 时传入 `BasePostureDamage` |
| ReliefPosture    | /                                    | /                      | 架势自动恢复满值。**离开 KnockDown 收尾、脱战恢复等统一入口**（不暴露 `MaxPosture`） |
| ClearPoseBroken  | /                                    | /                      | 清除削轫破防效果                                        |
| RestorePoise     | /                                    | /                      | 恢复韧性到 MaxPoise（Tick 里调用）                        |
| EnterGuard       | /                                    | /                      | 进入格挡：置 bIsGuarding，记录 LastGuardTime             |
| ExitGuard        | /                                    | /                      | 退出格挡                                            |
| NotifyDodgeStart | float（Time）                          | /                      | 记录闪避起手时刻，供完美闪避窗口判定使用                            |
| SetInvincible    | bool（bInvincible）                     | /                      | 开关无敌。由 `ANS_IFrame` 的 Begin / End 调用              |
| EndPerfectDodge  | /                                     | /                      | 完美闪避收尾：若仍在无敌则关无敌并补一段尾巴。由 Combat 调用 |
| ReceiveExecutionDamage | float（HealthPercent）   | bool（bDead）          | 处决/投技专用伤害：按 MaxHealth × HealthPercent 直扣，不走防御减免；生命值变化后广播 OnHealthChanged。**2026.12.19 起打击帧统一由 `BPI_Execution.OnGrabDamage()` 调用**（`BPC_Combat` 玩家攻方 / `BPC_AttackTrace` 敌人攻方双端实现），通知内不重复播死亡 / RagDoll / 溶解 |
| GetHealthPercent | /                                   | float（0~1）            | 当前血量比例，供 HUD 等 UI 层读取（不暴露原始值）             |
| GetPosturePercent| /                                   | float（0~1）            | 当前架势比例，供 HUD 等 UI 层读取（不暴露原始值）             |
| GetIsInvincible  | /                                   | bool（bInvincible）      | 当前是否处于无敌（含完美闪避尾巴）。**只读**，供调试可视化与表现层查询；写入仍只走 `SetInvincible` |

`ReceiveDamage` **的四个输出含义：**

| 输出              | 含义                                        |
| --------------- | ----------------------------------------- |
| HitOutCome      | `Ignore` 无伤 / `Hit` 普通受击 / `Blocked` 格挡生效 / `BreakPoise` 格挡中韧性归零 / `BreakPosture` **架势归零（防御崩坏）** |
| bPerfectBlock   | 是否完美格挡（完全免伤）                              |
| IsBroken        | **本次攻击是否破韧**（Poise 归零）—— 直通 `TakeDamage` 的返回值，不再存成员变量 |
| bPerfectDodge   | 是否完美闪避（在无敌帧内**且**处于完美窗口）                  |

**`BreakPoise` 与 `BreakPosture` 是两条平行线：**

```
BreakPoise   = 格挡中 Poise 归零 → HandleGuardBreak → HitHeavy + GuardBreak 蒙太奇（韧性逻辑）
BreakPosture = Posture 归零（格挡或命中共通）→ HandleBreakPosture → KnockDown（架势逻辑）
两者同时归零 → BreakPosture 优先（KnockDown 比 HitHeavy 高一级）
```

**判定优先级（顺序不能调）：**

```
① 已死亡                        → Ignore
② 无敌中（bInvincible 或 无敌尾巴）
     且在完美窗口内              → Ignore + bPerfectDodge = true
     仅无敌、不在完美窗口        → Ignore，bPerfectDodge = false
③ 格挡 + 正面 + Poise>0         → 完美格挡窗口内？Blocked + bPerfectBlock 免伤（架势不扣）
                                  否则：最终伤害 = Base×(1−GuardDamageReduction)
                                        最终削轫 = BasePoiseDamage × GuardPoiseScale
                                        最终架势 = BasePostureDamage
                                        TakeDamage(三者) →
                                          bPostureBroken？→ BreakPosture
                                          bIsBroken？     → BreakPoise
                                          否则            → Blocked
④ 其余（含背面格挡）             → 最终伤害 = Base×(1−Defense)，削轫/架势原值
                                  TakeDamage(三者) →
                                    bPostureBroken？→ BreakPosture（优先于 HitHeavy）
                                    bIsBroken？     → Hit + IsBroken=true
                                    否则            → Hit
```

**② 的两个条件是 `AND`：只判时间会把闪避结束后的受击误判成完美；只判无敌会把整个无敌区间都算成完美，缓冲带就没了。**

**破韧不单独存状态：**

```
韧性扣除与破韧判断都在 TakeDamage 内部完成（扣到 0 时返回 bIsBroken = true）
ReceiveDamage 把它直通为 IsBroken 输出，不再维护 bPoiseBroken 成员变量
→ 调用方拿到 IsBroken 决定破韧表现（硬直/动画/音效），无需再查询 Attribute
```

**⭐ 这是「规范 · 状态表达」第 ② 条的直接应用：能从函数返回值得到的，不要额外存 bool。**

**六个输入的分工：**

| 输入 | 参与判定 | 用途 |
| --- | --- | --- |
| `ST_AttackData` | ✅ | 伤害倍率、削轫倍率 |
| `BaseDamage` | ✅ | 基础伤害 |
| `攻击者位置` | ✅ | **算受击方向**（正面 / 背面 / 左 / 右） |
| `HitPoint` | ❌ | **只用于表现**：火花位置、震屏位置、FOV 特写锚点 |
| `BasePoiseDamage` | ✅ | 基础削轫 |
| `BasePostureDamage` | ✅ | 基础架势伤害（攻击方传 `GetPostureAttack()`） |

**⭐ `攻击者位置` 与 `HitPoint` 是两个不同的量，不能互相替代：**

```
攻击者位置 → 判断「攻击从哪个方向来」→ 决定正面/背面格挡
HitPoint   → 判断「打在哪里」       → 决定火花生成在哪里

贴身攻击时两者相差很小，长武器时相差很大
用 HitPoint 算方向 → 长武器从侧面挥来会被判成正面格挡
用攻击者位置做火花 → 火花会在敌人身上而不是武器接触点
```

**⚠️ `HitPoint` 不参与任何判定，加它只是为了让表现层有正确的锚点。**

**韧性为 0 时格挡完全失效，完美格挡也一并失效。**

**架势（Posture）与韧性平行、独立结算：**

```
Posture 满值 = 稳，0 = 崩（初始 = MaxPosture）
格挡与命中都扣架势（命中扣得更多），归零 → BreakPosture → KnockDown
与 Poise 互不替代：Poise 归零走 HitHeavy/GuardBreak，Posture 归零走 KnockDown
```

| 变量 | 类型 | 默认 | 说明 |
| --- | --- | --- | --- |
| `Posture` | float | 100 | 当前架势（初始 = `MaxPosture`） |
| `MaxPosture` | float | 100 | 上限 |
| `PostureAttack` | float | 10 | 攻击方的架势攻击力（含武器加成，`GetPostureAttack` 读取） |
| `LastCombatTime` | float | -9999 | 最后一次参与战斗的时刻（脱战判定） |
| `CombatDisengageTime` | float | 5.0 | 多久无战斗交互视为脱战（秒） |
| `PostureRegenRate` | float | 30 | 脱战后的恢复速率（+值/秒） |

**架势恢复只有三条途径（全部收敛到 `ReliefPosture` / 脱战 Tick）：**

```
① 脱战：Now − LastCombatTime ≥ CombatDisengageTime → 以 PostureRegenRate 每秒恢复
② 离开 KnockDown（起身收尾）→ ReliefPosture() 回满
③ 接受投技 / 被处决结束后 → ReliefPosture() 回满（由演出收尾调用）
```

**`LastCombatTime` 刷新点：受击（`ReceiveDamage` 结算时）与攻击命中他人时。**

#### （3）BPI_CombatFeedBack

| 方法名             | 输入                                            | 输出  | 作用                                            |
| --------------- | --------------------------------------------- | --- | --------------------------------------------- |
| PlayHitFeedback | E_HitOutCome（Outcome），Vector3（ImpactLocation），bool（bPerfect），Actor（OtherActor），float（BaseHitStop） | /   | 播放命中音效、顿帧、屏幕抖动                                |
| PlayHitStop     | Actor，float                                   | /   | 根据命中者与时长播放顿帧                                  |
| EndHitStop      | /                                             | /   | 离开顿帧                                          |
| PlayEnemySlowMo | float（Scale），float（Duration） | /   | **只放慢全场敌人，不播任何音效**（自带恢复计时）。完美闪避传 (0.1, 0.5)，完美格挡传 (0.15, 0.12) |
| PlayPerfectDodgeStartSound | float（Duration）                  | /   | 播放完美闪避开始音，并在 **Duration 后自动播结束音**（内部计时，见下） |
| PlayPerfectBlockSound | /                                     | /   | 播放完美格挡撞击音（单一瞬间态，无尾音计时）               |
| PlayLocalSlowMo       | float（Scale），float（Duration）   | /   | 对单个 Actor 播放局部时间膨胀，击倒/处决等局部打击感用      |
| ApplyLocalSlowMo      | float（Scale），float（Duration）   | /   | 由 PlayLocalSlowMo 派发，对当前 Actor 单体执行，防递归        |
| PlayKnockdownSound    | /                                     | /   | 架势归零倒地瞬间的击倒音效（MS_Knockdown_Impact）           |
| PlayGrabImpactSound   | /                                     | /   | 投技命中帧音效（MS_Grab_Impact）                              |
| PlayDeathSound        | /                                     | /   | 死亡瞬间音效（MS_Death_Impact）                               |
| SetAttackWarning      | bool（bActive）                     | /   | 开关攻击预警：开启全身红光+描边并播放预警音，关闭恢复         |
| SetKnockdownFeedbackPlayed | bool（bPlayed）                 | /   | 设置/复位击倒表现标记：false 允许下一次击倒播放表现，true 表示本周期已播放 |

**音效接口与慢动作接口是分离的两组，不能合并：**

```
完美闪避：PlayPerfectDodgeStartSound(0.5) + PlayEnemySlowMo(0.1, 0.5)
完美格挡：PlayPerfectBlockSound()          + PlayEnemySlowMo(0.15, 0.12)

⚠️ 如果音效写在 PlayEnemySlowMo 内部，完美格挡调用慢动作时会误播闪避音效
```

**`BPC_CombatFeedBack` 内部的音效收尾（不对外暴露）：**

| 名称 | 归属 | 说明 |
| --- | --- | --- |
| `PlayPerfectDodgeEndSound()` | **【内部函数】** | 由 `PlayPerfectDodgeStartSound` 的计时器触发，播结束音 |
| `PlayPerfectDodgeEndSound` | 变量 | 结束音资产 |
| `PerfectDodgeEndSoundVolume` | 变量 | 结束音音量 |
| `PerfectDodgeSoundTimer` | 变量 | 开始音 → 结束音的计时器句柄 |
| `PerfectBlockSound` | 变量 | 完美格挡撞击音资产 |

**⭐ 结束音不做成接口，理由和 `RestoreSlowMo` 一样 —— 它是「开始动作的收尾」，由发起方自己计时，外部不需要也**不能**直接调：**

```
PlayPerfectDodgeStartSound(Duration) 【接口实现】
  ├─【1】Clear and Invalidate Timer(PerfectDodgeSoundTimer)   ← 防叠加
  ├─【2】Spawn Sound 2D: PerfectDodgeStartSound
  └─【3】Set Timer by Event(Duration → PlayPerfectDodgeEndSound)

PlayPerfectDodgeEndSound() 【内部函数】
  └─ Spawn Sound 2D: PerfectDodgeEndSound（Volume = PerfectDodgeEndSoundVolume）
```

**⚠️ 第 1 步不能省：连续两次完美闪避时，第一次的结束音会和第二次的开始音叠在一起。这和 `PlayEnemySlowMo` 里「先 RestoreSlowMo 再重启」是同一个道理。**

#### （4）BPI_Motor

| 方法名                | 输入                          | 输出   | 作用               |
| ------------------ | --------------------------- | ---- | ---------------- |
| ApplyKnockback     | Vector3（Force），bool（bIgnoreMove） | /    | 施加一个冲量           |
| SetMotionProfile   | ST_MotionProfile（profile）   | /    | 设置代码位移的基础变量      |
| StartMotion        | /                           | /    | 开始代码位移           |
| StopMotion         | /                           | /    | 停止代码位移           |
| IsMoving           | /                           | bool | 当前是否在代码位移中       |
| IsBeingKnockedBack | /                           | bool | 当前是否在被击退         |
| SetGravity         | float（Scale）               | /    | 设置重力倍率           |
| ResetGravity       | /                           | /    | 重力恢复默认值          |
| SetMotionScale     | float（Scale）               | /    | 位移速度倍率。完美闪避时降到 0.3 控距离，收尾必须复位为 1.0 |
| SetMoveSpeed       | float（Speed）               | /    | 设置 `MaxWalkSpeed`。敌人用它做巡航 / 追击分速（见 [docs/03 巡航系统](03-enemy.md)） |

#### （5）BPI_Effect

> 特效层接口，实现在 `BPC_Effect`（所有 Character 统一挂载）。**只负责按类型生成特效并管理生命周期，不判断生死 / 状态 / 距离。**

| 方法名        | 输入                                                                                       | 输出 | 作用                                          |
| ---------- | ---------------------------------------------------------------------------------------- | -- | ------------------------------------------- |
| PlayEffect | E_EffectType（Type），Vector3（Location），bool，SceneComponent（AttachTo），Name（SocketName） | /  | 按类型查 `DT_Effects` 播放特效；调用方只传类型，不传资产引用         |
| SetEffectActive | E_EffectType（Type），bool（bActive） | /  | 开合某类持续 / 两段式特效（如武器刀光）：`true` 开启、`false` 关闭；与一次性 `PlayEffect` 区分 |
| StartDissolve | float（Duration） | /  | 死亡溶解：对角色 Mesh 各材质槽生成 MID，逐帧把材质与 Niagara `NS_Dissolve` 的 `Dissolve` 参数从 1 驱动到 0，溶解完 `Deactivate` 并销毁组件 |
| PlayEffectByTransform | E_EffectType（Type），FTransform（Transform） | /  | 世界位置 + 朝向瞬发特效（如命中火花）：调用方传 `Make Transform(ImpactPoint, ImpactNormal→Rotator)`，与附着式 `PlayEffect` 分工 |

> **数据驱动**：特效资产与播放规则（是否挂接、生命周期）来自 `ST_EffectData` / `DT_Effects`，`PlayEffect` 不接受资产引用 —— 避免调用方 Cast 具体特效蓝图。
>
> **⚠️ 待核对**：`PlayEffect` 第 3 个 `bool` 参数及 `SceneComponent` / `Name` 的具体语义（如是否覆盖 `ST_EffectData.bAttachDefault`、挂接组件与 Socket 名）以 `BPC_Effect` 蓝图函数面板为准。
>
> **取组件（已确认）**：`GetEffectComponent` 已是 `BPI_CharacterBase` 的接口函数（2026.12.19 核实，接口数 12 → 15 的一部分），调用方统一经基类接口取目标角色的 `BPC_Effect`。
>
> **溶解驱动（死亡，2026.12.19 统一收尾）**：死亡与处决致死的收尾统一走 `BPI_CharacterBase.PlayDeadEffect`（守卫 `IsDead`，非致死的投技 / 普通演出空跑），由它播放死亡特效并按定时销毁角色蓝图；Ragdoll 由两端通用通知 `AN_DeathToRagdoll`（`Code/AnimNotify/`，死亡蒙太奇与处决受方蒙太奇共用）在确认 `IsCharacterDead` 后调 `BPI_CharacterBase.StartRagdoll` 切换。`BPI_Effect.StartDissolve` 仍由特效层提供（对 Mesh 各材质槽创建 MID，逐帧驱动材质与 `NS_Dissolve` 的 `Dissolve` 参数 1→0，灰尘只在溶解边缘出现，溶解完 `Deactivate` 并销毁组件）。**玩家与敌人两端都按定时销毁（玩家不再保留尸体）**；死亡 UI 与销毁时机的先后、收尾内部节点顺序以编辑器为准。
> ⚠️ 旧文档写的 `AN_Enemy_DeathToRagdoll` 在工程内不存在，实际资产是 `Code/AnimNotify/AN_DeathToRagdoll`。
>
> **`PlayEffect` vs `PlayEffectByTransform`**：`PlayEffect` 为附着式（挂到组件 / Socket、跟随），适合持续 / 附着类特效；`PlayEffectByTransform` 为世界位置 + 朝向瞬发（`FTransform`），适合命中火花等一次性世界特效。命中分流规则（完美闪避 / 无敌不播、`Blocked`→`BlockSpark`、其余→`HitSpark`）见 [docs/02](02-player.md)（玩家）/ [docs/03](03-enemy.md)（敌人）。
>
> **查表链（2026.12.19 核对，`FX-01` 接入最容易漏的一步）**：`EffectTypeToName`（`Map<E_EffectType, Name>`）→ Map Find 出 `RowName` → `GetDataTableRowFromName(DT_Effects)` → `EffectData` → `SpawnSystemAttached` / `SpawnSystemAtLocation`（按 `bAttachDefault` / `bContinuous` / `LifeSpan`）。**只在 `DT_Effects` 加行、不在 `EffectTypeToName` 补映射 → Map Find 失败，特效静默不播（不报错、无日志）。**

### 2）CharacterBase 数据类型

#### （1）CharacterBase 枚举

##### 一，E_AttackType（攻击类型）

| 枚举值    | 枚举含义 |
| ------ | ---- |
| Common | 普通攻击 |
| Sweep  | 横扫（近距离慢招，原地） |
| Lunge  | 突进（远距离；仅枚举值，无数据行） |
| Crush  | 破防重击（近距离慢招，高削轫打穿格挡；敌人对格挡中的玩家选招，2026.12.13 接入） |
| Slam   | 环身震地（360° 绕背惩罚；敌人对侧后方玩家选招，2026.12.14 接入） |

> 共 5 值（`Common` / `Sweep` / `Lunge` / `Crush` / `Slam`），新值一律追加末尾，禁止插中间。**具体序列需在编辑器核对**（`Code/Enum/E_AttackType`）。

##### 二，E_HitOutCome（受击类型）

| 枚举值     | 枚举含义 |
| ------- | ---- |
| Ignore  | 忽略   |
| Hit     | 普通受击 |
| Blocked | 防御   |
| BreakPoise | 格挡中韧性（Poise）归零 —— 韧性逻辑，走 `HandleGuardBreak` |
| BreakPosture | 架势（Posture）归零 —— 架势逻辑，走 `HandleBreakPosture` → KnockDown |
| Execution | 处决伤害结算完成（由 `ReceiveExecutionDamage` 产生，供表现层区分） |

> **共 6 个值。** `BreakPoise` 与 `BreakPosture` 平行：前者是格挡被击碎（HitHeavy），后者是防御崩坏（KnockDown）。两者同时触发时 `BreakPosture` 优先。

##### 三，E_HitDirection

| 枚举值   | 枚举含义 |
| ----- | ---- |
| Front | 前方   |
| Back  | 后方   |
| Left  | 左边   |
| Right | 右边   |

##### 四，E_Team（阵营）

| 枚举值       | 枚举含义          |
| --------- | ------------- |
| Neutral   | 中立 / 无阵营（环境物件） |
| Player    | 玩家            |
| Enemy     | 敌人（含训练木桩）     |

> **资产位置**：`Code/Enum/E_Team`，与 `E_AttackType` / `E_HitOutCome` / `E_HitDirection` 同目录。
>
> **新值一律追加在末尾，不要插入中间** —— 插在中间会让已保存资产按旧索引解析。
>
> 敌我判定统一走 `BPI_CharacterBase.IsHostile`，规则：**对方未实现接口 / 同队 → `false`；不同阵营 → `true`**。`Neutral` 不做例外，所以「忘记配 Team」的失败表现是「打不到它」而不是「互相误伤」。
>
> **归属**：阵营是所有角色的固有属性（玩家 / 敌人 / 未来的友军共用一套），因此属于 CharacterBase 层，不属于 EnemyBase。

##### 五，E_DeathType（死亡类型）

| 枚举值       | 枚举含义    |
| --------- | ------- |
| None      | 无 / 默认  |
| LightHit  | 轻受击致死   |
| HeavyHit  | 重受击致死   |
| KnockDown | 倒地致死    |
| Execution | 处决致死    |

> **共 5 个值，追加在末尾。** 玩家侧用于选 `DT_Reactions` 的 `Death_*` 蒙太奇；敌人侧写小黑板 `DeathType`，供 `BTT_PlayEnemyDeath` 选 `DT_EnemyReactions` 的死亡行。
>
> **2026.12.19 调整**：处决死亡类型改用 `E_DeathType.Execution`（**不再借用 `None` 的空值保护语义**，`None` 仍只表示「无 / 未设置」）；`Execution` 的死亡动画绑定置空，处决死亡**不参与正常死亡动画分派**；`BPC_AI` / `BT_EnemyBase` / `BTT_PlayEnemyDeath` 的死亡分支随之调整，处决死亡不再依赖行为树每帧轮询去播死亡蒙太奇。具体绑定与分支节点以编辑器为准。

##### 六，E_EffectType（特效类型）

| 枚举值            | 枚举含义 |
| -------------- | ---- |
| HitSpark       | 命中火花 |
| DeathDissolve  | 死亡溶解 |
| ExecutionBurst | 处决爆发 |
| SweepDust      | 横扫扬尘 |
| TrailSlash     | 武器刀光（持续 / 两段式，由 `BPI_Effect.SetEffectActive` 开合） |
| BlockSpark     | 格挡火花 |
| None           | 空值保护（默认 / 无特效） |

> **共 7 个值（2026.12.19 核对实际顺序）：`HitSpark`(0) / `DeathDissolve`(1) / `ExecutionBurst`(2) / `SweepDust`(3) / `TrailSlash`(4) / `BlockSpark`(5) / `None`(6)。** 由 `PlayEffect` / `PlayEffectByTransform` 作为查 `DT_Effects` 的键；新增类型只在末尾追加，禁止插中间。`None` 作空值 / 默认保护；`PerfectBlockSpark` / `GuardBreakSpark` 暂缓（后续在末尾追加）。
>
> **旧表勘误（2026.12.19）**：本表原先只列 6 个值、**漏了 `TrailSlash`**；武器刀光对应的枚举值是 **`TrailSlash`**（不是 `WeaponTrail`），原「⚠️ 待确认：刀光迁到特效层后是否已加入 `E_EffectType` 值」由本次核对关闭。
>
> **资产状态**：`ExecutionBurst` / `SweepDust` 两个值的 Niagara 资产已由 `FX-00` 补齐（见文末「特效资产清单」），但 `DT_Effects` 行与调用点仍待 `FX-01`；`DeathDissolve` 无数据行（溶解走 `StartDissolve` 直连 `NS_Dissolve`）。

##### 七，E_ExecutionType（处决类型）

| 枚举值     | 枚举含义 |
| ------- | ---- |
| None    | 空值保护 / 不执行处决（按现有失败收尾处理） |
| Normal  | 正常倒地处决（优先判定） |
| Backstab | 背刺处决（普通敌人 + `AIState == Idle` + 背后半角 <60° + 水平距离 ≤200cm） |

> **资产位置**：`Code/Enum/E_ExecutionType`，与 `E_Team` / `E_AttackType` 同目录。
>
> **归属**：处决类型是所有角色共用的分类结果（不属 Player / Enemy 专属），因此归 **CharacterBase 层枚举**，与 `E_Team` 同理；不要放进 `docs/02` 的 Player 专属枚举。
>
> **写入与消费**：由玩家侧 `BPC_Combat.JudgeExecuteType(TargetActor)` 判定并返回，`Switch on E_ExecutionType` 分流；普通处决优先 → 背刺 → `None`。设计见 [14，玩家背刺处决设计](14-backstab-design.md)。新值按规范只追加在末尾；实际枚举序列需在编辑器核对。

#### （2）结构体

##### 一，ST_AttackData

| 值名               | 类型           | 默认值     | 含义                           |
| ---------------- | ------------ | ------- | ---------------------------- |
| ID               | name         | none    | 动作名                          |
| Montage          | 动画蒙太奇        | none    | 动作播放的 montage                |
| SectionStart     | name         | none    | montage 开始播放的片段              |
| Next             | ST_Edge 数组   | none    | 下一个动作名以及进入所需的操作              |
| CancelStart      | float        | 0       | 取消窗口打开的时间                    |
| DamageRate       | float        | 0       | 伤害倍率                         |
| PoiseDdamageRate | float        | 0       | 削轫倍率（**资产里就是两个 d，别改成 Ddamage 以外**） |
| HitStop          | float        | 0       | 顿帧时长                         |
| LaunchEnemy      | Vector3      | （0，0，0） | 命中敌人时对敌人的力                   |
| LaunchSelf       | Vector3      | （0，0，0） | 命中敌人时对自己的力                   |
| MotionSelf       | Vector3      | （0，0，0） | xy 表示位移方向，z 表示对角色向上的力        |
| CanUseInAir      | bool         | false   | 是否可以在空中使用                    |
| PlayGravity      | float        | 1       | 使用时角色的重力                     |
| MoveSpeed        | float        | 600     | 水平移动速度（大于 610 才有代码位移）        |
| MoveFriction     | float        | 8       | 移动时角色摩擦力                     |
| bLockPelvisZ     | bool         | false   | 是否锁定 Pelvis 骨骼的 z 坐标         |
| AttackType       | E_AttackType | Common  | 动作的攻击类型                      |

##### 二，ST_Edge

| 值名     | 类型          | 默认值  | 含义           |
| ------ | ----------- | ---- | ------------ |
| NextID | name        | none | 下一个动作的 ID    |
| Input  | E_InputType | none | 进入下一个动作所需的输入 |

##### 三，ST_MotionProfile

| 值名           | 类型      | 默认值     | 含义   |
| ------------ | ------- | ------- | ---- |
| speed        | float   | 0       | 水平速度 |
| direction    | vector3 | （0，0，0） | 水平方向 |
| friction     | float   | 8       | 摩擦力  |
| gravityScale | float   | 1       | 重力大小 |

##### 四，ST_EffectData

| 值名           | 含义                                        |
| ------------ | ----------------------------------------- |
| EffectAsset  | 特效资产引用（该类型要播放的 Niagara / 粒子）              |
| bAttachDefault | 是否默认挂接到角色（false 则在世界固定位置生成）              |
| bContinuous  | 是否持续 / 两段式特效（`true` 由 `SetEffectActive` 开合，`false` 为一次性瞬发） |
| LifeSpan     | 生命周期秒数（0 表示由资产自定）                          |

> `DT_Effects` 以 `E_EffectType` 为行，行结构即 `ST_EffectData`。**当前仍只有 3 行：`HitSpark` / `TrailSlash` / `BlockSpark`**（2026.12.19 核对）；`ExecutionBurst` / `SweepDust` 两行待 `FX-01` 补。字段类型与默认值以编辑器结构体为准（`bContinuous` 一行按 `FX-01` 2026.12.19 核对补入）。

### 3）死亡 / 处决物理收尾链（2026.12.19 统一）

普通死亡与处决死亡**共用同一个收尾口**，不再为处决单开通知或单开死亡动画分派。

```text
① 致死来源
   普通受击致死 → E_DeathType = LightHit / HeavyHit / KnockDown（走既有死亡蒙太奇分派）
   处决 / 背刺致死 → E_DeathType = Execution（死亡动画绑定置空，不参与正常死亡动画分派）
                     伤害唯一入口：BPI_Execution.OnGrabDamage()
                       → 目标 BPI_CharacterBase.GetAttributeComponent
                       → BPI_Attribute.ReceiveExecutionDamage(1.0)
                     通知内不重复播死亡 / RagDoll / 溶解

② 物理收尾（两端通用通知）
   AN_DeathToRagdoll（Code/AnimNotify/，死亡蒙太奇与处决受方蒙太奇共用）
     → Owner Cast BPI_CharacterBase
     → IsCharacterDead 守卫
     → BPI_CharacterBase.StartRagdoll()

③ 统一收尾口
   BPI_CharacterBase.PlayDeadEffect（BP_Player / BP_EnemyBase 各实现一份）
     → 守卫 IsDead（非致死的投技 / 普通演出空跑）
     → 播放死亡特效 + 按定时销毁角色蓝图（玩家与敌人两端相同）
     → 不再新增专用通知

④ 攻击者侧收尾
   HandleExecutionCompleted：受害者已死时只清处决记录，
   不得重播死亡蒙太奇、不得重复溶解
```

**要点：**

```
① 处决死亡不再借用 E_DeathType.None —— None 只表示「无 / 未设置」
② 处决死亡不再依赖行为树每帧轮询去播死亡蒙太奇（BPC_AI / BT_EnemyBase / BTT_PlayEnemyDeath 已随之调整）
③ 玩家与敌人走同一条收尾链；玩家同样按定时销毁（不再保留尸体）
④ 收尾内部节点顺序、定时时长、死亡 UI 与销毁的先后以编辑器为准
```

### 4）特效资产清单（2026.12.19 `FX-00` 落地）

`FX-00` 补齐 `E_EffectType` 中两个「有枚举值、无资产」的空位，**新增且仅新增 4 个资产**：

| 资产 | 路径 | 说明 |
| --- | --- | --- |
| `NS_ExecutionBurst` | `/Game/Code/VFX/Execution/` | 处决 / 背刺打击帧爆发；3 个 GPU Sprite 发射器（`ExecutionAfterglow` / `BurstCore` / `BurstShards`），峰值 12+42+16 = 70 粒子（≤120） |
| `M_ExecutionBurst` | `/Game/Code/VFX/Execution/` | `MSM_Unlit` + `Additive`；贴图复用 `/Game/Code/Textures/Realistic_VFX_Textures/T_Impact_Flare` |
| `NS_SweepDust` | `/Game/Code/VFX/Sweep/` | 横扫扬尘；2 个 GPU Sprite 发射器（`SweepMist` / `SweepGrit`），峰值 24+16 = 40 粒子（≤80） |
| `M_SweepDust` | `/Game/Code/VFX/Sweep/` | `MSM_Unlit` + `Translucent`；贴图复用 `/Game/Code/Textures/Infinity_VFX_Texture/Smoke/T_smokeSingle_01` |

**两系统共同约定（`FX-01` 接线按此写）：**

```
① 一次性：Loop Behavior = Once，Loop Duration 0.8s，播完即结束
   世界瞬发靠 SpawnSystem* + AutoDestroy 回收，循环系统会永久驻留
② bLocalSpace = true，FixedBounds ±100cm
   局部 +X = 传播正方向（爆发略向 +X 前冲；扬尘扇面沿局部 Y 展开）
③ 不依赖 Socket / Skeletal 采样 → 可在任意世界位置独立 SpawnSystemAtLocation
④ 只引用工程内贴图，无插件 / Marketplace 路径；编译 UpToDate、0 error
```

- `NS_ExecutionBurst` 参数：径向 outward 360~500cm/s + 前冲 50/55/28cm/s；`BurstCore` 尺寸 26~46、Lifetime 0.28~0.37；`ExecutionAfterglow` 尺寸 80~130、Lifetime 0.55~0.72（余波淡出）。
- `NS_SweepDust` 参数：`SweepMist` 用 `BoxLocation` 24×150×10、Z 偏移 10cm（贴地扇面）；`SweepGrit` 另加 `GravityForce` −280cm/s²。

**已知遗留（未修）**：5 条「GPU 发射器 + 动态边界」Warning（`Calculate Bounds Mode` 仍为 `Dynamic`，建议在发射器 Bounds 改为 `Fixed`，`FixedBounds` 已填）；`SweepMist` 横向扇面 150cm 压在规格下限（150~250cm）。

> **本次不改**：`DT_Effects`（仍 3 行）/ `E_EffectType`（仍 7 值）/ `ST_EffectData` / `BPC_Effect`（四个受保护资产开工前后 SHA256 一致，git 亦显示未改动）。查表补行、`EffectTypeToName` 映射与调用点接入仍属 `FX-01`。不新增接口，接口数保持 **153**。

---

