# 校对差异清单

> 本文件是模块文档。项目总导航、规范与历史见 [README.md](../README.md)。

## 10，校对差异清单

以下是本次扫描发现、与旧版 README 不一致的地方。已按「实际资产」更新到上文，这里留档备查。

> **注**：本清单是历史扫描留档，文中的「接口总数」累计数字截至当时（最大到 99）；当前权威接口总数以 README「0，接口总览」为准，**合计 153**（2026.12.19 起；此前为 150）。

### 已修正的文档错误

| #   | 位置                            | 旧版写法                             | 实际情况                                                                                                                         |
| --- | ----------------------------- | -------------------------------- | ---------------------------------------------------------------------------------------------------------------------------- |
| 1   | BPI_Attribute                 | 只有 8 个函数                         | 实际 12 个，补 `EnterGuard` / `ExitGuard` / `NotifyDodgeStart` / `RestorePoise`                                                   |
| 2   | BPI_Attribute.ReceiveDamage   | 描述为「是否完美格挡，以及是否破韧」               | 两个 bool 是 `bPerfectBlock` 和 `bPerfectDodge`，**没有破韧输出**                                                                       |
| 3   | BPI_ActionState               | 5 个函数                            | 实际 7 个，补 `SetState` / `SetCancelWindow`                                                                                      |
| 4   | BPI_CharacterBase             | 4 个函数                            | 实际 8 个，补 `GetMeshComponent` / `GetHitBoxComponent` / `GetWeapon` / `GetImpulse`                                              |
| 5   | BPI_Motor                     | 4 个函数                            | 实际 8 个，补 `IsMoving` / `IsBeingKnockedBack` / `SetGravity` / `ResetGravity`                                                   |
| 6   | BPI_Player                    | 14 个函数                           | **实际 9 个**：`GetMesh` / `GetHitBox` / `GetWeapon` / `GetAttributeComponent` / `GetCharacterMovement` 已上收到 `BPI_CharacterBase` |
| 7   | BPI_EnemyBase                 | 5 个函数                            | **实际 2 个**：`GetMesh` / `GetHitBox` / `GetEnemyAttributeComponent` 已上收到 `BPI_CharacterBase`                                   |
| 8   | BPI_AI                        | 7 个函数                            | 实际 9 个，补 `AI_SetAIState` / `HandleDamageApplied`（后续受击逻辑又扩到 12 个，见 #18）                                                          |
| 9   | BPI_LockOn                    | 5 个函数                            | 实际 6 个，补 `GetTarget`（后 `GetTarget` 并入 `GetFocusTarget`，降回 5 个，见 #30）                                                        |
| 10  | BPI_Combat                    | 7 个函数                            | **实际 7 个**：**没有** `ClearAttackData`；`MoveStart` / `MoveEnd` 已删除（位移改由 `ANS_Move` 直连 Motor）；新增 `EnterHit`                      |
| 11  | E_AIState                     | 4 个值                             | 实际 7 个，补 `HitLight` / `HitHeavy` / `KnockDown`                                                                               |
| 12  | ST_AttackData                 | 写作 `PoiseDamageRate`             | 资产里是 `PoiseDdamageRate`（多一个 d）                                                                                               |
| 13  | 缺失整节                          | 无                                | 补 `BPI_GameState` / `E_EnemyAttackType`                                                                                      |
| 14  | BPI_HIt                       | 1 个函数（EnterHit）                  | **已删除**，`EnterHit` 合并进 `BPI_Combat`，签名改为 `(E_ActionState HitType, E_HitDirection HitLoc)`                                    |
| 15  | BPI_Combat.MoveStart/MoveEnd  | 2 个函数                            | **已删除**，`ANS_Move` 改为直连 `BPI_Motor.StartMotion` / `StopMotion`                                                               |
| 16  | AN_MoveEnd                    | 独立通知                             | **已删除**。`ANS_Move` 的 NotifyEnd 已负责收尾，该通知与它重复                                                                                 |
| 17  | BPI_Attribute / BPC_Attribute | Code/ActorComponent/DamageSystem | 已迁到 `Code/ActorComponent/Attribute`                                                                                          |
| 18  | BPI_AI / BPI_AttackTrace      | BPI_AI 9 个、BPI_AttackTrace 2 个；`AI_SetAIState` 无返回值；`HandleDamageApplied` 参数待确认 | BPI_AI 12 个（补 `AI_ResetAIState` / `AI_GetHitStamp` / `AI_ConsumeHit`），`AI_SetAIState` 改为返回 bool；BPI_AttackTrace 3 个（补 `PlayHitMontage`）；`HandleDamageApplied` 参数为 `(E_HitOutCome, E_HitDirection, bool)`；接口总数 82 → 86 |
| 19  | 完美闪避 / 闪避四向            | 接口总览停在 86，无受击状态机之外的功能章节 | 总数 86 → 90：BPI_Attribute 12→13（`SetInvincible`）、BPI_CombatFeedBack 3→4（`PlayPerfectDodgeSlowMo`）、BPI_ActionState 7→8（`ClearDodgeCD`）、BPI_Player 9→10（`GetCameraComponent`）；新增 `8，功能实现` 与 `9，运行导图` 两个一级模块 |
| 20  | BPI_Player 相机相关            | 只有 `GetDirectorComponent`          | 已改名为 `GetCameraDirectorComponent`；并新增 `GetCameraComponent`（返回 UE 的 `CameraComponent`，与 `BPC_CameraDirector` 不是一回事，两者可同时存在） |
| 21  | 完美闪避的收尾方式              | 文档写的是「判定成功即立即取消闪避 + 全局时间膨胀」 | 改为「动画继续播，靠时间 / 距离先到收尾 + 只慢敌人」：新增 `EndPerfectDodge`（尾巴判断收进 Attribute）、`SetMotionScale`（位移衰减），接口总数 90 → 92；`bPerfectDodgeUsed` 成为防重复的唯一保证 |
| 22  | 闪避的默认方向                  | 无输入一律前闪                        | 无输入时按索敌状态决定：`E_LockOnState` 为 `Soft` / `Hard` → 默认右闪，`None` → 默认前闪；有输入时永远以输入为准。不使用距离阈值 |
| 23  | 完美闪避的残影                  | 文档未涉及                            | 新增 `M_Afterimage` / `BP_Afterimage` / `BPI_Afterimage` + `BPI_Player.StartAfterimage` / `StopAfterimage`，接口总数 92 → 94；`ActiveGhosts` 必须清理，否则只有首次完美闪避能出残影 |
| 24  | 完美闪避反击                    | 完美闪避后没有限时反击奖励              | 新增反击窗口：窗口内轻 / 重击选择 `Counter_L1` / `Counter_H1` 起始行，后续连招继续走 `ST_AttackData.Next`；窗口过期回归普通攻击，接口不新增 |
| 25  | 武器刀光                        | 攻击蒙太奇没有统一的刀光开关              | 新增 `M_WeaponTrail` / `NS_WeaponTrail` / `ANS_WeaponTrail`；通过 `BPI_WeaponBase.SetTrailActive(bool)` 控制 Niagara Ribbon，接口总数 94 → 95（后续已迁移到 `BPI_Effect.SetEffectActive`，见 README 2026.12.03） |
| 26  | 攻击令牌                        | 文档 3.6 要求「同屏 1~2 个敌人同时进攻」，工程内无实现 | `BPI_GameState` 接入 `AddToken` / `RemoveToken` / `HasToken`；`Tokens` 用 `Map<Actor, Float>` 记录持有时刻；`BTT_EnemyAttack` 申请、`BPC_AttackTrace` 归还、`BP_GameState` 三层兜底；`BPI_CharacterBase` 新增 `IsCharacterDead`，接口总数 95 → 96 |
| 27  | 敌我阵营 + AI 分层重构             | 无阵营概念，敌人会互相误伤；AI 每帧 `ComputeNextState` 直接覆盖状态，攻击中被切走导致「一边跑一边砍」 | 新增 `E_Team` 与 `BPI_Attribute.GetTeam`、`BPI_CharacterBase.IsHostile`；`BPI_AI` 12 → 9，删除 `AI_AddPerceivedActor` / `AI_RemovePerceivedActor` / `AI_RefreshTarget` / `HandleDamageApplied`（转内部方法）、`AI_ResetAIState`（无引用），`AI_SetAIState` 改名 `AI_SetState`，新增 `AI_TryEnterState` / `AI_ReturnToInitialState`；决策权移到已接入的 `BTS_UpdateAIState`，`BPC_AI` 退化为仲裁器；Chase 使用行为树内置 `BTTask_MoveTo`，目标键为 `TargetActor`；接口总数 96 → 95 |
| 28  | 完美格挡                        | 完美格挡只停留在 `ReceiveDamage` 的返回值，没有任何后续奖励；格挡没有冷却，可以无限重进 | 新增 `8，功能实现 · 3）完美格挡` 整节；`E_CounterType` 取代 `bCounterWindowOpen`（`None` / `Block` / `Dodge`，Dodge 优先级更高），`CounterTypeUsed` 取代 `bCounterUsed`；`BPC_Attribute` 新增 `bPerfectBlockUsed` 与 `OnPerfectBlock` 分发器；`BPC_Combat` 新增 `GuardCD` / `LastGuardEndTime` / `TryGuard` / `SetLastGuardEndTime` / `HandlePerfectBlock`，`OpenCounterWindow` 改收 `E_CounterType`；`DT_Attacks` 新增 `BlockCounter_L1..L4` / `BlockCounter_H1..H3`；接口总数 95 → 98（`BPI_Combat` 7 → 9、`BPI_CameraDirector` 1 → 2）；**普通格挡受击（`Blocked` 非完美）的表现与状态处理尚未定稿，本节不含** |
| 29  | 完美格挡的反馈                  | 完美格挡只有震屏，且不够大；`ReceiveDamage` 拿不到击中点；`PlayHitStop` 只对传入的攻击者生效，做不到"双方都停"；完美闪避与完美格挡共用一个抖动资产 | `ReceiveDamage` 新增 `HitPoint` 入参（第三个仍是攻击者位置 —— 判定用位置、表现用击中点，不能互相替代）；`OnPerfectBlock` 改为带 `Vector3`；`PlayPerfectDodgeSlowMo` 改名 `PlayEnemySlowMo(Scale, Duration)`（闪避 0.1/0.5，格挡 0.15/0.12）；顿帧改为双方各调 `PlayHitStop(Self, 0.04)`，明确不用 `GlobalTimeDilation`（会拖慢 `Set Timer` 导致反击窗口变长）；新增 `BPI_CameraDirector.PlayPerfectBlockCloseUp`（FOV 特写 `BaseFOV−16`，`TickComponent` 三阶段插值，**用 `Get Game Time in Seconds` 而非 `DeltaTime`** 规避顿帧冻结）；新增 `E_CloseUpPhase`（`None` 兼作空闲态，不再需要 `bCloseUpActive`）；`E_CameraShakeType` 补 `PerfectDodge`（共 6 个，文档此前漏写）；`BPCS_PerfectBlock` 参数改为冲击型（`BlendInTime = 0`），`BPCS_PerfectDodge` 已拆分但参数暂不调；接口总数仍为 98 |
| 30  | BPI_LockOn.GetTarget          | 文档与实际都列有该函数，`GetFocusTarget` 与 `GetTarget` 并存 | 实际已删除，内容并入 `GetFocusTarget`（锁定中返回锁定对象，未锁定时返回候选）；`BPI_LockOn` 6 → 5，接口总数 98 → 97 |
| 31  | BPI_CombatFeedBack            | 4 个函数；`PlayEnemySlowMo` 内部播完美闪避音效 | 实际 6 个：新增 `PlayPerfectDodgeStartSound(Duration)` / `PlayPerfectBlockSound`；**音效已从 `PlayEnemySlowMo` 移出**，慢动作接口只调时间膨胀；结束音 `PlayPerfectDodgeEndSound` 为【内部函数】由开始音的计时器触发；接口总数 97 → 99 |
| 32  | DT_Attacks 的 BlockCounter_*  | 文档写轻击 4 段 + 重击 3 段（对齐闪避反击） | 实际是轻击 `BlockCounter_L1~L2` + 重击 `BlockCounter_H1~H2`，共 4 行；比闪避反击（轻 4 + 重 3）短，是有意设计。`Montage_BlockCounter` 已建，格挡反击链路已打通 |
| 33  | BPC_Attribute.bPoiseBroken    | 作为成员变量存储破韧状态 | **已删除**：变量完全没被读取（韧性扣除与破韧判断都在 `TakeDamage` 内部），改用内部变量；`ReceiveDamage` 输出从 3 个变 4 个（新增 `IsBroken`），直通 `TakeDamage` 的返回 |
| 34  | BPC_ActionState.CanTransitionTo | 转场只查转场矩阵 | 新增 `bCanCancel` 判断：攻击态 + 取消窗口内 → 允许转出到 Locomotion。**无后续连招时攻击后摇可被输入取消**，是 `CanTransitionTo` 唯一改动，见 8-8 |

### 需要在编辑器里处理的遗留问题

```
① BPI_Combat 里没有 ClearAttackData（降级 P2，暂不立项）
   属 BPC_Combat 内部职责，无外部调用需求
   仅当确认「攻击数据残留导致下次攻击误用」的真实 bug 时，
   再在 BPC_Combat 内部加私有清理函数并单独立项（不新增接口）
   在此之前不作为待办执行

② BPI_Interaction 已删除（原为空壳）

③ GetAttibuteComponent 的拼写问题已随迁移消失
   玩家侧那个少一个 r 的 GetAttibuteComponent 已删除，
   统一使用基类的 GetAttributeComponent（拼写正确）

④ ST_AttackData.PoiseDdamageRate 拼写多一个 d
   同上，改名要连带所有读取点

⑤ 原 BPI_AI.HandleDamageApplied 已转为 BPC_AI 内部方法
   受击流程改为 Attribute.OnDamageApplied → 内部处理 → AI_TryEnterState
   不再作为接口暴露，外部不应再有绑定残留

⑥ Get* 归属已统一到 BPI_CharacterBase（已完成）
   基类持有：GetAttributeComponent、GetCombatFeedbackComponent、GetMotorComponent、
             GetCharacterMovement、GetMeshComponent、GetHitBoxComponent、
             GetWeapon、GetImpulse

   BPI_Player 只剩 9 个玩家专属函数
   BPI_EnemyBase 只剩 2 个敌人专属函数（GetAttackTraceComponent、GetAIComponent）

   ⚠ 待确认：基类的 GetHitBoxComponent 是否计划改名为 GetWeaponHitBox
     当前编辑器里仍显示 GetHitBoxComponent，本文档按实际名字记录

⑦ 二进制扫描的坑（给以后自己看）
   UE 保存蓝图后，name table 里仍保留已删除函数的 FName。
   直接 grep .uasset 会搜到 GetMesh / GetHitBox 这类历史名字，误判为"函数还在"。
   确认接口函数一律以编辑器「我的蓝图 → 函数」面板为准

⑧ BPI_Combat.EnterHit 的参数名和类型不一致
   实际签名：EnterHit(HitType : E_ActionState, HitLoc : E_HitDirection)
   第二个参数类型已经是「方向」了，但 pin 名还叫 HitLoc（位置）
   建议改名为 HitDirection，否则读代码的人会以为要传坐标

⑨ AN_Cancel 已实现 SetCancelWindow（2026.12.11 核对后划掉）
   原记「空壳 / 尚未接入」已过期
   实际链路：GetOwner → Cast BPI_Player → GetActionStateComponent
             → Cast BPI_ActionState → 接口消息 SetCancelWindow
   被 32 个 Montage 引用（Montage_G_A1_* / Montage_A_A7_* / Montage_Dodge 等）
   → 处置：不删除、不改动（原「二选一」的前提不成立）
   取消窗口同时受 ST_AttackData.CancelStart 驱动，二者关系本文不定论

⑩ 静态弧面刀光已废弃，BP_Slash / BPI_Slash 已删除
   刀光改用 NS_WeaponTrail 的 Ribbon Renderer
   静态弧面需要为每个攻击方向单独对齐 socket 坐标系，已确认不划算
   ⚠ M_SwordSlash 材质已无引用，可一并删除

⑪ BPC_AttackTrace 的 TraceStart / TraceEnd / TraceColor 是伤害判定
   不是调试绘制，与玩家侧判定同源
   → 判定框可视化调试工具仍然缺失，这是调招式数据时的主要盲区

⑫ ActorComponent 蓝图里不能用 Timeline 节点
   Blueprint 的 Timeline 依赖 UTimelineComponent 作为成员，
   而 Add Component(Timeline) 只在 Actor 蓝图里提供
   → BPC_Combat / BPC_CameraDirector / BPC_Attribute / BPC_Motor
     等组件里右键搜不到 Timeline
   → 组件内需要插值的一律用 TickComponent 手动推进
     （Set Timer by Event 在组件里可用，顿帧 / 慢动作的恢复不受影响）

   ⚠ 组件内做主插值时，时间源要用 Get Game Time in Seconds，
     不能用 Tick 的 DeltaTime 累加 —— 顿帧会把该 Actor 的
     DeltaTime 压到 0，插值会被冻住

⑬ 死亡流程未设计（玩家 + 敌人）
   现状：
     玩家死亡 → 仅取消交互，无死亡动画收尾、无重开/复活流程
     敌人死亡 → 仅进入 Dead 终态，无尸体处理、无清理流程
   Dead 是受控终态枚举，但「终态之后」的流程完全没有
   → 不是 bug，是缺口。做死亡流程时统一设计：
     玩家：死亡表现 → UI → 重开
     敌人：死亡表现 → 令牌归还（三层兜底里的死亡路径确认）→ 尸体/销毁
   → 2026.12.19 已基本闭环：玩家死亡 UI / 重开（`docs/02` 4 节）与敌人死亡表现 / 销毁均已落地，
     死亡 / 处决致死的物理收尾统一为
     `AN_DeathToRagdoll` → `BPI_CharacterBase.StartRagdoll` → `BPI_CharacterBase.PlayDeadEffect`
     （死亡特效 + 定时销毁，玩家与敌人两端相同）；**处决死亡无死亡蒙太奇**（`E_DeathType.Execution` 动画绑定置空），见 ⑲。
     仍未逐条核对：玩家死亡 UI 弹出与定时销毁的先后；敌人令牌归还的死亡路径

⑭ ATK-01 Crush 已落地（2026.12.13）
   新增：BTD_TargetGuarding（Enemy/AI/Decorator/，BTDecorator_BlueprintBase，
     PerformConditionCheckAI 只读查询玩家 Guard 状态）、
     E_AttackType 末尾追加 Crush（现 4 值）、
     DT_EnemyAttacks 新增 Crush 行（PoiseDdamageRate 2.0~2.5）、
     BT_EnemyBase Selector 在 Sweep 之前插入 Crush 分支
     （BTD_TargetGuarding + 距离≤200 + Cooldown 6s → RowName="Crush"）
   BTS_UpdateAIState 零改动、黑板零新增、无新接口 → 接口数不变 150

⑯ DESIGN-ATK-EXPAND 复核（2026.12.13，未实施）
   ATK-02 示例需从 AIController 获取受控 Pawn；全向命中须核对预警边界与窗口去重。
   见 docs/16-atk-expand-design.md 第 0 节；Slam 待立项，接口不变。
   → 2026.12.14 已落地，见 ⑰；本条「未实施 / 待立项」表述已过期。

⑮ C++ 模块已启用，项目转为「蓝图 + C++」混合（2026.12.13）
   引擎 UE 5.8；新增 `Source/ActProject` 模块（Target ×2 / Build.cs / 模块 h+cpp），
     `.uproject` 增 `Modules` 段（按规范由用户手动改）
   试点类 `UBTDecorator_DistanceThreshold`（`Source/ActProject/AI/`，零蓝图接口依赖）
     已在 BT 挂载 + PIE 验证通过（C++ 类可见、Add Decorator 出现、行为等价）
   过渡方案 `UBTD_TargetGuarding`（反射桥接：FindFunction + ProcessEvent 调蓝图接口消息）
     已产出；`Guard` 枚举整数值需在编辑器核对；接口改名会静默失效
   AI 不直接编辑 `.uasset`（规范第 10 条）；include 铁律：双引号 + 相对自身目录最短路径（防 C1083）
   接口数不变 150；`docs/00-ai-onboarding.md` 已同步项目状态与 C++ 约定

⑰ ATK-02 Slam 已落地 + 转向重构（2026.12.14）
   新增第 5 招 Slam（环身震地，360° 绕背惩罚）：
     `Montage_E_G_Slam`（`Content/Enemy/Animation/Montage/Slam/`）、
     `E_AttackType` 末尾追加 `Slam`（现 5 值，序列需在编辑器核对）、
     `DT_EnemyAttacks` 新增 Slam 行（数值以编辑器为准）、
     `BT_EnemyBase` 攻击 Selector 顺序 `Crush → Slam → Sweep → Common`、
     `BPC_AttackTrace` 增加 Slam 全向判定（开窗偏移=0、覆盖半径，构造需在编辑器核对）
   新增 C++（`Source/ActProject/AI/`，均只读不写、无黑板键）：
     `UBTDecorator_TargetOffAngle`（`BTD_TargetOffAngle.h`，继承 `UBTDecorator_BlackboardBase`，
       经 `GetAIOwner()` → `GetPawn()` 取自身，水平夹角 > `AngleThreshold` 默认 60° 判侧后；
       自身 / 目标 / 黑板 / 键名无效或向量退化 → false，无反射）
     `UBTT_FocusOnTarget`（`BTT_FocusOnTarget.h`，继承 `UBTTask_BlackboardBase`，
       逐帧 `RInterpConstantTo` 对准黑板目标；`RotationSpeedDegPerSec` 360 / `YawTolerance` 5° /
       `MaxDuration` 2s，超时也成功；同步 `SetControlRotation`）
   转向重构：`BTS_UpdateAIState` 移除每帧 `InterpSpeed` 转向（原逻辑会在进攻击前强制面向目标，
     使 `TargetOffAngle` 永远判不出侧后、Slam 永不触发）；改由正面对敌分支前置
     `UBTT_FocusOnTarget` 显式对准，**Slam 分支不放**（保留侧后判定窗口）
   ⚠ 待实测：追击（Chase）途中敌人不再自动转向目标；受击后「由 Chase 朝向自然面向玩家」
     （见 ⑬ 相关表述与 docs/03 受击来源节）是否仍成立，需在编辑器确认
   ⚠ 文档偏差：`docs/tasks/ATK-02-slam-implement.md` 第 D 节示例代码（`UBTD_TargetOffAngle` /
     `UBTDecorator` / `GetOwner()` / `TargetActorKey`）与实际入库代码不一致，以 Source 为准；
     蒙太奇实际名 `Montage_E_G_Slam`，非任务包写的 `Montage_Enemy_Slam`
   无新增接口 → 接口数不变 150

⑱ 玩家背刺处决设计定稿（2026.12.17，仅设计、未实施）
   `docs/14-backstab-design.md` 经用户确认定稿；此前仅存在于任务包 `DESIGN-BACKSTAB`（待执行），
   现任务状态改为「设计已完成（待实施）」。本项不改任何 `.uasset` / 接口，只同步文档。
   设计要点：
     入口沿用 `IA_Execute → TryEnterState(Exec) → GetExecuteTarget（前方通道最近命中，遮挡行为不变）
       → BPI_Combat.DoExecution(TargetActor)`
     Combat 初级过滤只判有效敌人 / 存活；新增【内部函数】`JudgeExecuteType(TargetActor)`：
       正常倒地处决优先 → 背刺 → 均不成立返回 `E_ExecutionType.None`
     蓝图枚举 `E_ExecutionType` 已创建于 `Code/Enum/E_ExecutionType`（与 `E_Team` 同目录，
       归 CharacterBase 层枚举；`None` / `Normal` / `Backstab`，实际序列以编辑器为准）
     背刺条件：普通敌人（精英暂不开放）+ `AIState == Idle`（不调 `AI_GetCurrentTarget`）
       + 玩家位于敌人背后半角 <60°（水平向量，点积 < -0.5）+ 水平中心距离 ≤200cm；
       暂不判高度差、玩家朝向或扩展范围检测
     演出与伤害：`DT_Executions` 新增 `Backstab` 行点播（`Montage_Stealth_Applier` /
       `Montage_Stealth_Applyee`，非 `Montage_Paired_Stealth_*`）；普通敌人必杀
       `ExecutionHealthPercent = 1.0`，伤害走 `BPI_Attribute.ReceiveExecutionDamage(HealthPercent)`；
       复用处决 FOV / 双方顿帧 / 局部慢速；完全静默（不调 `Report Noise Event`、不写 `AI_HandleHit`）
     通知：攻方打击帧 `AN_GrabDamage` 扩为双路分发（敌人仍走 `BPI_AttackTrace.OnGrabDamage`，
       玩家攻方走新增【接口】`BPI_Combat.OnGrabDamage()`，`bGrabDamageApplied` 防重，受方不承担）
   ⚠ 接口数：当前总览仍为 150；实施 `BPI_Combat.OnGrabDamage` 后 `BPI_Combat` 13 → 14、合计预计 150 → 151
   ⚠ 待人工实施：枚举 / 内部函数 / 数据行 / 蒙太奇 / 通知双路 / 新接口；`Exec` 失败恢复路径需在编辑器核对
   已同步文档：README（目录 + 计划 #8）、`docs/00`、`docs/02`、`docs/03`、`docs/06`、本文件、
     `docs/tasks/README.md`、`docs/tasks/DESIGN-BACKSTAB.md`
   → 2026.12.19 已实施，但落点与本条设计不同（`OnGrabDamage` 落在 `BPI_Execution` 而非 `BPI_Combat`），
     实际接口数 150 → 153，见 ⑲

⑲ 处决伤害接入 + 处决 / 死亡物理收尾统一（2026.12.19，已实施）
   资产由用户在编辑器手动完成并已跑通；本条只同步文档。
   处决伤害：
     `BPI_Execution` 新增【接口】`OnGrabDamage()`（`BPC_Combat` / `BPC_AttackTrace` 双端实现）
     `BPI_AttackTrace.OnGrabDamage()` 移除
     `AN_GrabDamage` 从「敌人 AttackTrace 专用」改为统一走 `BPI_Execution.OnGrabDamage`
       （沿用 `AN_GrabLoopStart` 的既有双路探测：先 `GetAttackTraceComponent`、为空再 `GetCombatComponent`，
        Cast 目标为接口 `BPI_Execution`，不再按 Owner 的 `BPI_EnemyBase` / `BPI_Player` 分叉）
     `BPC_Combat` 只对本次有效的处决 / 背刺演出实例响应（判型 `Backstab`、目标有效且存活、单次结算守卫防重），
       经目标 `BPI_CharacterBase.GetAttributeComponent` → `BPI_Attribute.ReceiveExecutionDamage(1.0)` 结算，
       通知内不重复播死亡 / RagDoll / 溶解
     判型沿用【内部函数】`JudgeExecuteType`（正常倒地处决优先 → 背刺 → `None`）与 `E_ExecutionType`；
       `DT_Executions.Backstab` 行（`Montage_Stealth_Applier` / `Montage_Stealth_Applyee`）已就绪
   死亡 / 处决物理收尾：
     处决死亡类型改用 `E_DeathType.Execution`（不再借用 `None` 的空值保护语义，`None` 仍只表示「无 / 未设置」），
       其死亡动画绑定置空，处决死亡不参与正常死亡动画分派
     `AN_DeathToRagdoll`（`Code/AnimNotify/`）泛化为两端通用通知（死亡蒙太奇与处决受方蒙太奇共用）
     收尾统一走 `BPI_CharacterBase.PlayDeadEffect`（守卫 `IsDead`，非致死的投技 / 普通演出空跑），
       由它播放死亡特效并按定时销毁蓝图；不再新增专用通知
     攻击者 `HandleExecutionCompleted` 在受害者已死时只清处决记录，不得重播死亡蒙太奇或重复溶解
     `BPC_AI` / `BT_EnemyBase` / `BTT_PlayEnemyDeath` 的死亡分支随 `E_DeathType.Execution` 与空死亡动画调整，
       处决死亡不再依赖行为树每帧轮询去播死亡蒙太奇
   接口数（已按编辑器面板核实）：`BPI_Execution` 4 → 5、`BPI_AttackTrace` 9 → 8、
     `BPI_CharacterBase` 12 → 15（新增 `GetEffectComponent` / `PlayDeadEffect` / `StartRagdoll`），合计 **150 → 153**
   📌 历史行口径变化：README「历史」2026.12.19 行最初写 `BPI_CharacterBase` 12 → 13、合计 150 → 151
     （注明「以编辑器面板核对为准」）；面板核实后已由用户更新为 12 → 15 / 150 → 153，与本条一致。
     同步任务不改历史行，过程留档于此。
   ✅ 已确认（2026.12.19）：玩家死亡同样走 `PlayDeadEffect` 定时销毁（不再保留尸体）；
     README 历史行当时把「玩家尸体保留 / 死亡 UI 与定时销毁的边界」留作待确认，现按用户确认写入各文档
   ⚠ 旧文档写的 `AN_Enemy_DeathToRagdoll` 在工程内不存在，实际资产是 `Code/AnimNotify/AN_DeathToRagdoll`
   ⚠ 待核对：玩家死亡 UI 弹出与 `PlayDeadEffect` 定时销毁的先后、销毁时长；
     `PlayDeadEffect` / `StartRagdoll` 的精确签名；`BTT_PlayEnemyDeath` / `BPC_AI` 死亡分支的节点级改动
   已同步文档：README（历史 / 总纲通知列表 / 接口总览 / 计划 #8 #9）、`docs/00`、`docs/01`、`docs/02`、
     `docs/03`、`docs/06`、`docs/14`、`docs/tasks/README.md`、`docs/tasks/EXEC-02-execution-completion.md`、
     `docs/tasks/DESIGN-BACKSTAB.md`
   🔎 2026.12.19 复核（对 `.uasset` 只读扫描名表，非面板核对）：`BPI_Execution` 含 `OnGrabDamage`；
     `BPI_AttackTrace` 已无 `OnGrabDamage`；`BPI_CharacterBase` 含 `GetEffectComponent` / `PlayDeadEffect` / `StartRagdoll`；
     `AN_GrabDamage` 引 `BPI_Execution` + 双路探测（`GetAttackTraceComponent` / `GetCombatComponent`）、不再引 `BPI_AttackTrace`；
     `AN_DeathToRagdoll` 为 `IsCharacterDead` 守卫 + `StartRagdoll`（内部不含 `PlayDeadEffect`，与「收尾口独立」口径一致）；
     `E_DeathType` 含 `Execution`。文档侧无 `AN_Enemy_DeathToRagdoll` / `BPI_AttackTrace.OnGrabDamage` / 「玩家尸体保留」残留 —— 与本条一致

⑳ FX-00 两套 Niagara 特效资产落地（2026.12.19，已实施）
   资产由 Aura 在编辑器内产出，AI 侧只出规格并做只读核对；本条只同步文档。
   新增且仅新增 4 个资产（路径与命名与 `FX-00` 任务包完全一致）：
     /Game/Code/VFX/Execution/NS_ExecutionBurst + M_ExecutionBurst
     /Game/Code/VFX/Sweep/NS_SweepDust        + M_SweepDust
   两系统共同项：Loop Behavior = Once、Loop Duration 0.8s、bLocalSpace = true、FixedBounds ±100cm；
     不依赖 Socket / Skeletal 采样（可任意世界位置 SpawnSystemAtLocation）；只引用工程内贴图、无插件 / Marketplace 路径；
     编译 UpToDate、0 error
   NS_ExecutionBurst：3 个 GPU Sprite 发射器（ExecutionAfterglow / BurstCore / BurstShards），峰值 70 粒子（≤120）
   NS_SweepDust：2 个 GPU Sprite 发射器（SweepMist / SweepGrit），峰值 40 粒子（≤80）
   受保护资产未改动：DT_Effects（仍 3 行）/ E_EffectType（仍 7 值）/ ST_EffectData / BPC_Effect
     （开工前后 SHA256 一致，git 亦显示未修改）；不新增接口，接口数保持 153
   ⚠ 遗留（未修）：5 条「GPU 发射器 + 动态边界」Warning（Calculate Bounds Mode 仍为 Dynamic，建议改 Fixed）；
     SweepMist 横向扇面 150cm 压在规格下限（150~250cm）
   ⚠ 待核对：预览 / PIE 逐条验收记录未留档，按「未执行」处理
   ⚠ 待确认（工程配置）：工作区 `ActProject.uproject` 有一处**未提交**改动 —— `Plugins` 段新增启用 `Aura`（`SupportedTargetPlatforms: Win64 / Mac`）。
     README「历史」2026.12.19 FX-00 行只写了「资产由 Aura 在编辑器内产出」，未提插件启用；是否保留 / 是否入库由用户决定，AI 不改 `.uproject`
   📌 本次同步顺带修正的旧文档错误：
     ① docs/01 的 E_EffectType 表只列 6 值、漏了 TrailSlash —— 实际 7 值
        （HitSpark / DeathDissolve / ExecutionBurst / SweepDust / TrailSlash / BlockSpark / None）；
        武器刀光对应的枚举值是 TrailSlash（不是 WeaponTrail），原「⚠️ 待确认」项关闭
     ② docs/01 的 ST_EffectData 表缺 bContinuous 字段（实际 4 个字段）
     ③ docs/01 未记 BPC_Effect 的查表链（EffectTypeToName → GetDataTableRowFromName → SpawnSystem*），
        只加 DT 行不加映射会静默不播
   FX-01 状态：资产阻塞解除，转「待执行」（DT_Effects 补 2 行 + EffectTypeToName 映射 + 调用点）
   已同步文档：README（计划 #9）、`docs/01`（枚举表 / 结构体表 / 查表链 / 新增「特效资产清单」）、
     `docs/10`（新增第 9 节：一次性世界瞬发特效）、`docs/16`（SweepDust 依赖状态）、
     `docs/tasks/README.md`、`docs/tasks/FX-00-niagara-assets.md`、`docs/tasks/FX-01-remaining-effects.md`
```

---

[↑ 回到 README](../README.md#目录)
