# ActGame

动作战斗游戏 · UE5 蓝图 + C++ 项目

> **项目状态**：本项目**已从纯蓝图转换为「蓝图 + C++」混合项目**（UE 5.8，2026.12.13 启用 C++ 模块并跑通试点链路）。后续逻辑优先用 C++ 实现，蓝图只作资产与配置层；**AI 不直接编辑任何 `.uasset`**（见规范第 10 条）。新会话开工前请先读 `docs/00-ai-onboarding.md`。

README 负责项目入口、历史、规范和接口总览；功能细节按模块收录于 docs/。

> **校对说明**：接口函数清单以蓝图编辑器「我的蓝图 → 函数」面板为准。UE 的 name table 会保留已删除函数的 FName，直接扫描 .uasset 会产生误报。

## 历史

| 日期         | 修改内容                 | 具体内容                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    | 修订人 |
| ---------- | -------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --- |
| 2026.10.3  | 初稿                   | 系统概括                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    | 作者  |
| 2026.10.4  | 切换引擎                 | 转为 UE                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   | 作者  |
| 2026.10.4  | 角色控件                 | 角色控件关系图                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 | 作者  |
| 2026.10.11 | 角色锁定                 | 角色锁定系统                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  | 作者  |
| 2026.10.12 | 设置锁定组件               | 更新组件关系图                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 | 作者  |
| 2026.10.24 | 仓库初始化                | UE 工程首次提交                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               | 作者  |
| 2026.10.31 | 项目资产入库               | `Config` / `Content Code` / `Player` / `Enemy` 自有资产；补充引擎角色模板资源（骨骼网格 / 动画 / 材质）                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          | 作者  |
| 2026.10.31 | 分层重构                 | Attribute / ActionState / Combat 三层职责重划；补 `ReceiveDamage` 受击判定与 `ClearPoseBroken`；ActionState 去掉 Motor 依赖                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               | 作者  |
| 2026.10.31 | 震屏链路                 | `CombatFeedBack` 经 `BPI_CameraDirector.Shake` 接回震屏；`DT_Attacks` 攻击数据更新                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  | 作者  |
| 2026.11.01 | 位移与受击                | 位移职责移交 Motor；接入玩家受击逻辑                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   | 作者  |
| 2026.11.01 | 目录重构                 | Attribute 迁至 `ActorComponent/Attribute`；`BPI_HIt` 并入 `BPI_Combat`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       | 作者  |
| 2026.11.02 | 运行导图                 | 新增玩家 / 敌人 Mermaid 运行导图；README 增加三级目录与锚点校验                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               | 作者  |
| 2026.11.03 | 敌人受击                 | 受击状态机 + 受击表现链路                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          | 作者  |
| 2026.11.05 | 完美闪避                 | 无敌帧 / 完美窗口 / 慢动作奖励；README 重构为「功能实现 + 运行导图」                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              | 作者  |
| 2026.11.05 | 闪避收尾                 | 改为延时收尾 + 只慢敌人；闪避默认方向按索敌状态                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               | 作者  |
| 2026.11.06 | 闪避表现                 | MetaSound 合成起始音；PoseableMesh 姿态残影                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       | 作者  |
| 2026.11.06 | 闪避反击                 | 完美闪避反击窗口与分离动作冲量                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         | 作者  |
| 2026.11.07 | 刀光                   | 改用 Niagara 条带拖尾，接入动画通知                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  | 作者  |
| 2026.11.08 | 攻击令牌                 | 限制同屏进攻人数，申请 / 归还 / 兜底三层                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 | 作者  |
| 2026.11.08 | AI 重构                | 敌人 AI 状态流重构，接入阵营系统                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      | 作者  |
| 2026.11.09 | 枚举归位                 | `E_Team` 迁至 CharacterBase 枚举                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            | 作者  |
| 2026.11.10 | 完美格挡                 | 完美格挡判定、格挡 CD、`Block` 反击窗口                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               | 作者  |
| 2026.11.13 | 格挡反馈增强               | `ReceiveDamage` 加 `HitPoint`；顿帧改双方各停；`BPCS_Perfect` 拆分重命名为 `BPCS_PerfectBlock` 并新建 `BPCS_PerfectDodge`；`BPI_CameraDirector` 新增 FOV 特写接口，并已接入 `PlayHitFeedback` 的 `bPerfect` 分支（震屏 + 音效 + FOV 三项反馈全部打通）                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  | 作者  |
| 2026.11.13 | 完美格挡与反击              | 补充完美格挡实施进度表与（12）完美格挡反击小节；`BPI_CombatFeedBack` 4 → 6（新增 `PlayPerfectDodgeStartSound` / `PlayPerfectBlockSound`），结束音转为【内部函数】由开始音计时；`BlockCounter_*` 实际只有 `H1`，轻击四段与 `H2/H3` 待补                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            | 作者  |
| 2026.11.14 | 完美格挡反击数据表            | `DT_Attacks` 补齐 `BlockCounter_L1~L2 / H1~H2` 四行，`Montage_BlockCounter` 蒙太奇已建，格挡反击轻 2 + 重 2 = 4 行，与闪避反击轻 4 + 重 3 有意区分                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    | 作者  |
| 2026.11.14 | 攻击后摇取消与破韧精简          | `CanTransitionTo` 加 `bCanCancel` 判断，无后续连招时攻击后摇可被输入取消；删除 `bPoiseBroken` 成员变量，`ReceiveDamage` 直通 `TakeDamage` 的破韧返回并作为 `IsBroken` 输出（三个输出变四个）                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             | 作者  |
| 2026.11.14 | 普通格挡受击设计             | 新增 8-3（13）普通格挡受击：弱震屏 0.8 + 沉闷格挡音 + 双方各 0.02s 顿帧，无慢速无 FOV，保持格挡姿态；含节流（音高 ±5% / 震屏递减）与破韧 Guard Break 第二步方案                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 | 作者  |
| 2026.11.14 | 普通格挡受击实现             | `OnDamageApplied(Blocked)` → `HandleGuardHit`：查 `DT_Reaction` 的 `BlockHit` 行播蒙太奇，`bReliefOriginal=true` 播完保持 Guard；新增 `DT_Reaction`（复用 `ST_AttackData`，仅读 Montage / SectionStart / LaunchSelf / MotionSelf / MoveSpeed / MoveFriction）；破韧直接返回 `Hit` 不经本链路；上半身分离方案（Layered Blend Per Bone + UpperBody Slot，Slot 名即开关，默认 DefaultSlot 全身）                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  | 作者  |
| 2026.11.17 | 上半身分离实现              | `ABP_Player` 接入 Layered Blend per Bone + UpperBody Slot（**仅上半身，下半身层未实现**）：`Montage_BlockHit` 改走 `DefaultGroup.UpperBody`，上半身受击、下半身保持 BlockState，滑步修复；三条硬约束（混合深度必须 0、`DefaultSlot` 必须在 LayeredBlend 之后、`MainPose` 缓存只包状态机输出）记入 8-3（13.5）；插槽管理器注册 `UpperBody`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             | 作者  |
| 2026.11.17 | 结构文档补全               | 新增 3-0「敌人 vs 玩家双轨制」：敌人不挂 `BPC_Combat`，BT/BTS/BTT 决策、`BPC_AttackTrace` 只做 montage 播放 + BB 写入；规范 1 新增⑥「战斗反馈由攻击方发起、镜头一律玩家」（单玩家视角的有意简化，双人/内讧需改路由）；13.4 震屏链路写明攻击方调 `PlayHitFeedback` → 无条件取玩家 CameraDirector；遗留问题⑬标注玩家/敌人死亡流程未设计；反应表资产名统一记录为 `DT_Reactions`                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  | 作者  |
| 2026.11.17 | 文档拆分                 | README 瘦身为「入口 / 历史 / 规范 / 接口总览」，模块内容按 12 个文件拆分到 `docs/`：01 CharacterBase、02 Player、03 EnemyBase、04 WeaponBase、05 独立接口、06 动画通知、07 敌人受击、08 完美闪避、09 完美格挡、10 其他功能、11 运行导图、12 校对清单；00 接口总览保留在 README                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         | 作者  |
| 2026.11.17 | 格挡破防与完美窗口区间化         | 普通格挡受击 + 格挡破防双分支：`OnDamageApplied` 先分 `HitOutCome`，`Blocked` 走 `HandleGuardHit`，`BreakPoise` 单独路由 `HandleGuardBreak`（ExitGuard → HitHeavy → 全身 `GuardBreak` montage → 收尾回 Locomotion）；完美窗口改为区间 `PerfectGuardWindowStart/End` + `IsPerfectBlock()`（架刀瞬间不再算完美）；格挡 CD 从 `BPC_Combat` 迁入 `BPC_ActionState`（`CanGuard` / `UpdateGuardCD` / `ClearGuardCD`，与闪避 CD 对称），删除 `BPI_Combat.SetLastGuardEndTime`；接口数 99 → 101（ActionState 8→11、Combat 9→8）                                                                                                                                                                                                                                                                                                                                                                                                           | 作者  |
| 2026.11.17 | 输入重绑：Shift 双功能       | 闪避迁至左 Shift：点按（<0.2s）闪避、长按（≥0.2s）奔跑；删除 `IA_Run` / `IA_Dodge` 只留 `IA_Shift`；增强输入事件全部移除，改为 `BP_Player` Tick 纯轮询（`ShiftPressStartTime` 单一写者、松开当帧触发，消除点按延迟）；奔跑为 Locomotion 内速度档位（`E_MoveState.Run`）不进 `BufferInput`；闪避可取消格挡（方案 A：ExitGuard，收尾不回格挡）                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          | 作者  |
| 2026.11.17 | 玩家架势与 KnockDown 收尾   | `Posture` 与 `Poise` 平行：架势归零返回 `BreakPosture` → `HandleBreakPosture` → 玩家 `KnockDown`；`BreakPoise` 维持原韧性破防 → `HandleGuardBreak`，两者不互相替代；`TakeDamage` 改为接收最终 `PostureDamage`，只负责扣血/韧/架势并返回两个破坏结果，最终倍率由 `ReceiveDamage` 计算；新增 `GetPostureAttack`、`ReliefPosture`；KnockDown 为不可幂等的受控状态，`Start → Loop → End`，Loop 通知启动 Timer，Timer 到期跳 End，Montage Completed 调接口化 `HandleKnockDownCompleted`，内部状态守卫 + `ReliefLocomotion`；正常完成和投技/处决演出结束均可调用该接口；接口数 101 → 105（Attribute 15→17、Combat 8→10）                                                                                                                                                                                                                                                                                                                                                                    | 作者  |
| 2026.11.22 | 敌人投技 / 玩家处决（测试版·变量化） | 投技变量化：新增 `DT_Executions` 数据表与 `ST_GrabMoveData` 结构体（`MoveType` / `StartSectionName` / `EndSectionName` / `TargetLocationOffset` / `RandomWeight` / `bEnabled` 等），按权重随机选行播放；`PlayExecutionVictim(RowName)` 改为带行名参数、无返回值的纯播放器；目标位置按受击者自身三轴计算（X 前后 / Y 左右 / Z 上下）；非所有处决 Montage 都是三件套，`StartSectionName` 指定起始片段，`EndSectionName` 指定 Loop 段跳转段；敌人播放完 Montage 后经 `BPC_AI` 回 `Idle`；新增 `BPI_Execution` 接口（`CanBeGrabbed` / `PlayExecutionVictim` / `JumpExecutionToEnd` / `HandleExecutionCompleted`）、`BPI_CharacterBase.GetMotionWarpingComponent`、`BPI_AttackTrace.OnGrabContact` / `OnGrabDamage`（占位）/ `OnGrabLoopStarted`；接口数 105 → 113（Execution +4、CharacterBase 10→11、AttackTrace 3→6）                                                                                                                                                                 | 作者  |
| 2026.11.22 | 击倒音效                 | 新增 `MS_Knockdown_Impact`（架势归零倒地瞬间：肉体闷响 + 地面撞击双层 MetaSound）与 `MS_Grab_Impact`（投技命中帧：摔投主体 + 锐利瞬态 + 噪声爆发三层 MetaSound），随机化音高/起点；`BPI_CombatFeedBack` 新增 `PlayKnockdownSound` / `PlayGrabImpactSound`，由 `HandleBreakPosture` 与 `OnGrabDamage` 经接口触发；起身音暂缓；接口数 113 → 115（CombatFeedBack 6→8）                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  | 作者  |
| 2026.11.23 | 玩家死亡状态               | `BPI_Attribute.IsDead` 为死亡唯一判据，`BPC_Combat` Tick 守卫式轮询（不满足不修改），`TryEnterState(Dead)` 为绝对终态；新增 `E_DeathType`（None / LightHit / HeavyHit / KnockDown / Execution），死亡蒙太奇全部放入 `DT_Reactions`（`Death_Light` / `Death_Heavy` / `Death_KnockDown` / `Death_Execution` / `Death_Default`），复用 `ST_AttackData` + `BPC_Motor` 播放通道处理位移；致死入口在受击分发最前判定 `IsDead`、写 `PendingDeathType` 后直接返回，不进普通受击/击倒流程；`HandleKnockDownCompleted` / `HandleExecutionCompleted` 加 `IsDead` 守卫，死人绝不回 `Locomotion`；接口数不变 115                                                                                                                                                                                                                                                                                                                                                            | 作者  |
| 2026.11.25 | 处决伤害与击倒反馈            | 处决伤害：`BPI_Attribute.ReceiveExecutionDamage(HealthPercent)` 按 `MaxHealth × Percent` 直扣、无视防御判定，百分比存 `ST_GrabMoveData.ExecutionHealthPercent`，由敌人 `OnGrabDamage` 在打击帧调用一次（`bGrabDamageApplied` 防重），`E_HitOutCome` 末尾追加 `Execution`；击倒反馈改为**受击者** `BPC_CombatFeedBack` **驱动**：`ApplyAttack` 仅调伤害与转发反馈（`ReceiveDamage` → 目标 `GetCombatFeedbackComponent` → `PlayHitFeedback`），`PlayHitFeedback`（5 输入不变）内 `BreakPosture` 分支 → `HandleKnockdownFeedback`（`MS_Knockdown_Impact` + CameraDirector `PlayKnockdownFOV`（`E_CloseUpPhase` 体系）+ 双方 `PlayHitStop` + 局部慢速）；新增 `BPI_CombatFeedBack.PlayLocalSlowMo(OtherActor, Scale, Duration)`（编排双 Actor 慢速）与 `ApplyLocalSlowMo(Scale, Duration)`（单体执行，防递归）；`BPI_CameraDirector.PlayKnockdownFOV`；受击者 `HandleBreakPosture` 删除全部表现调用只留状态与 Montage；接口数 115 → 119（Attribute 17→18、CombatFeedBack 8→10、CameraDirector 2→3） | 作者  |
| 2026.11.25 | 玩家 HUD 血条与架势条 | 新增 `WBPI_PlayerHUD.InitializeHUD(AttributeComponent)` 与 `RefreshHealthAndPosture` 接口；`BP_PlayerController.OnPossess` 创建 `WBP_PlayerHUD` 并明确 `AddToViewport`，通过 `BPI_CharacterBase.GetAttributeComponent` 初始化；HUD 改用每帧刷新以规避 `BPC_Attribute.BeginPlay` 晚于 `OnPossess` 的初始化时序，血量/架势比例读取统一走 `BPI_Attribute.GetHealthPercent` / `GetPosturePercent`，使用脏值比较避免无变化时重复 `SetPercent`；`OnHealthChanged` / `OnPostureChanged` 作为 Attribute 事件分发器保留，不由 HUD 绑定；架势条显示剩余比例；接口数 119 → 123（Attribute 18→20、WBPI_PlayerHUD +2） | 作者  |
| 2026.11.25 | 敌人击倒状态 | 敌人受击结果统一从 `BPC_Attribute.OnDamageApplied` 事件分发器获取，`BreakPosture` 不使用 `HitStamp` / `bHitPending` 重播机制，击倒禁止幂等；新增敌人专用 `DT_EnemyReactions`，不复用玩家 `DT_Reactions`；敌人倒地 Montage 采用 `Start → Loop → End`，`AN_Enemy_KnockDownLoopStart` 进入 Loop 后启动 Timer，Timer 到期跳转 `End`；`BPC_AttackTrace.PlayEnemyKnockDown` 为无返回值【事件】，使用 `PlayMontage` 播放；Montage 完成通过 `BPC_AttackTrace.OnMontageEnd` 事件分发器结束 BT Task，完成后 `ReliefPosture` → `AI_ReturnToInitialState`；AI 状态与装饰器负责过滤，执行逻辑不重复查询 AIState；死亡优先于击倒，死亡时清理倒地 Timer，不回流 Chase/Idle | 作者  |
| 2026.11.26 | 攻击预警与敌人击倒 | 新增 `ANS_AttackWarning` 覆盖攻击前摇段开合，由 `BPI_CombatFeedBack.SetAttackWarning(bool)` 控制，配合 `M_PP_WarningOverlay` 整面红光+脉动、`Custom Depth` 红色描边与 `MS_AttackWarning` 预警音；新增敌人专用 `DT_EnemyReactions`（不复用玩家 `DT_Reactions`）、敌人倒地 Montage（`Start → Loop → End`）、`AN_Enemy_KnockDownLoopStart`、`BTT_PlayEnemyKnockDown`；`BPI_AttackTrace` 新增无返回值事件 `PlayEnemyKnockDown` 与 `OnKnockDownLoopStarted`；敌人受击结果统一从 `BPC_Attribute.OnDamageApplied` 事件分发器获取，`BreakPosture` → `AI_TryEnterState(KnockDown)`，倒地期间禁止幂等；`ReliefPosture` → `AI_ReturnToInitialState`；死亡优先于击倒，死亡时清理倒地 Timer，不回流 Chase/Idle；接口数 125 → 127（Attribute 18→20，CombatFeedBack 10→12，AttackTrace 6→8） | 作者  |
| 2026.11.26 | 击倒效果防重复触发 | `PlayHitFeedback` 的 `BreakPosture` 分支增加击倒表现防重复判断：`bKnockdownFeedbackPlayed` 为 false 时播放击倒专属表现（`MS_Knockdown_Impact` + 击倒震屏 + 击倒 FOV + 局部慢速），为 true 时降级走普通命中表现；重复 `BreakPosture` 不再重复播放击倒表现，但仍触发普通命中反馈；`BPC_ActionState.TryEnterState(KnockDown)` 与 `BPC_AI.AI_TryEnterState(KnockDown)` 在当前已是 `KnockDown` 时返回 false，不重复进入状态；收尾（`HandleKnockDownCompleted` / `OnMontageEnd` 结束任务）统一复位标记，恢复后下次击倒可正常播放；敌人死亡状态尚未设计，先不处理；新增 `BPI_CombatFeedBack.SetKnockdownFeedbackPlayed(bool)` 接口，由组件自身维护击倒表现标记；接口数 127 → 128（CombatFeedBack 12→13） | 作者  |
| 2026.11.28 | 敌人三招与距离选招 | 敌人从一招扩展为三招按距离选择：`E_AttackType` 追加 `Sweep` / `Lunge` 两个值；`DT_EnemyAttacks` 新增 `Sweep` 行（慢横扫，<250 距离，前摇 0.85s，HitStop 明显更重，原地）；`BPI_AttackTrace.AttackByType` 增加行名输入 `RowName`，选项 A（改签名不新增接口），`BPC_AttackTrace` 按行名播放攻击，判定 Extent 暂仍取角色 HitBox 半尺寸；`BT_EnemyBase` Selector 下按距离区间互斥分支：Sweep 距离 ≤ 125，Common 距离 125~350；`BTS_UpdateAIState` 进入 Attack 的总距离阈值由 `AttackDistance` 调整到 350；`Common` 族随机取行规则留待后续；阶段一只实现 Sweep 打中链路，处决/弹反挂钩不进阶段一；接口数不变，保持 128 | 作者  |
| 2026.11.28 | 无敌与取消窗口查询接口 | 新增 `BPI_Attribute.GetIsInvincible()` → bool，落点 `BPC_Attribute`，`Return bInvincible`（变量名在编辑器核对）；新增 `BPI_ActionState.IsCancelWindowOpen()` → bool，落点 `BPC_ActionState`，`Return bCanCancel`（变量名在编辑器核对）；两者只读，供后续手感调整读取，不改变任何写入路径；接口数 128 → 130（Attribute 20→21、ActionState 11→12） | 作者  |
| 2026.11.28 | Common 族随机攻击（已实施） | `E_AttackType` 不新增 `Common2`，`DT_EnemyAttacks` 的 `Common1` / `Common2` 两行同标 `AttackType = Common`；随机决策下沉到 `BTT_EnemyAttack` 任务内部：收到 `Common` 且 `RowName` 为空时，筛出全部 `Common` 行等概率随机选一行，再调 `BPI_AttackTrace.AttackByType(Common, RowName)` 播放，`BPC_AttackTrace` 仍只按行名执行、不选招；`Common2` 前摇 0.35s、判定 2 段、`DamageRate` 0.7×2、小幅前压；`Common1` 保持现有前摇与数值；不改 `ST_AttackData`、不新增接口，接口数保持 130 | 作者  |
| 2026.11.28 | 敌人死亡状态 | 敌人死亡逻辑已落地：`E_AIState` 的 `Dead` 为最高优先级终态，`BPC_AI` 在 `HandleDeadState` 里得出 `DeathType`（`LightHit` / `HeavyHit` / `KnockDown`）写入黑板 `DeathType`，并 `AI_TryEnterState(Dead)` 进入绝对终态；`BT_EnemyBase` 的 Selector 首分支以 `AIState == Dead` 命中 `BTT_PlayEnemyDeath`，任务读黑板 `DeathType` 后通过接口 `BPI_AttackTrace.PlayEnemyDeath(E_DeathType)` 交给执行层；`BPC_AttackTrace` 按 `DeathType` 播放 `DT_EnemyReactions` 的 `Death_Light` / `Death_Heavy` / `Death_KnockDown` 行（对应 `Montage_HitLight_Death` / `Montage_HitHeavy_Death` / `Montage_KnockDown_Death`），`AN_Enemy_DeathToRagdoll` 通知触发切 Ragdoll，随后 `NS_Dissolve` 溶解并销毁 Actor；死亡时攻击令牌由 `BPC_AI` 自行归还，倒地 Timer 与 Box Trace 判定由 `BPC_AttackTrace` 自行清理，`BPC_AI` 不直接调用 `AttackTrace`；蒙太奇可覆盖，不额外 Stop 倒地段；新增接口函数 `BPI_AttackTrace.PlayEnemyDeath`，接口数 130 → 131（AttackTrace 8→9） | 作者  |
| 2026.11.28 | 敌人-玩家处决对称化 | 敌人-玩家处决逻辑已对称落地：`BPC_AttackTrace` 实现 `BPI_Execution` 接口（`CanBeGrabbed` / `PlayExecutionVictim` / `JumpExecutionToEnd` / `HandleExecutionCompleted`，敌人侧 victim 端）；玩家侧 `BPI_Combat` 新增接口函数 `DoExecution(Actor TargetActor)`（attacker 入口，逻辑与敌人 `AttackTrace.HandleGrabTransition` 对称）与 `OnGrabLoopStarted`（动画通知与任务同步）；`AN_GrabLoopStart` 增加双路探测：先检测 `GetAttackTraceComponent`，为空则再检测玩家 `GetCombatComponent`，确保双端均可作为处决发起者与受击者；不新增 `BPI_Execution` 接口函数（仍为 4 个），`BPI_Combat` 接口数 10 → 12，合计 131 → 133 | 作者  |
| 2026.11.28 | 玩家处决抗打断（Execute 状态） | `E_ActionState` 追加 `Execute` 枚举值，优先级与 `HitLight` 同级（高优先级受控态）；`BP_Player` 在角色蓝图层拦截处决期间的攻击输入与通道检测，`BPC_Combat` 在攻击入口读取 `GetActionState()`，`Execute` 期间不开 `Box Trace Multi`、不播放攻击蒙太奇，避免攻击打断处决动画；处决开始 `BPI_Attribute.SetInvincible(true)`，处决结束 `SetInvincible(false)`，防止处决期间被其他敌人伤害命中；敌人侧攻击决策前不检查玩家 `GetActionState() == Execute`（留待后续）；接口数不变，合计 133 | 作者  |
| 2026.11.30 | 文档同步 | 按工程实际内容同步模块文档：`E_ActionState` 新增 `Exec`（玩家处决过渡态；优先级低于 `HitLight`，仅非受控状态可进；枚举值追加末尾）；`BPI_Combat` 补 `DoExecution(Actor)` / `OnGrabLoopStarted`（10 → 12）；新增 `BPI_Execution` 章节（4 函数，玩家 `BPC_Combat` / 敌人 `BPC_AttackTrace` 双端实现）；`BPI_CharacterBase.IsCharacterDead` 更正为内部返回 `BPI_Attribute.IsDead`（同源便捷入口）；`E_AttackType` 补 `Sweep` / `Lunge`、`E_HitOutCome` 补 `Execution`（5 → 6）、`CharacterBase` 新增 `E_DeathType`（5 值）；`BPI_AttackTrace.AttackByType` 补 `RowName` 输入、新增 `PlayEnemyDeath`（8 → 9）；`docs/06` 补处决 / 投技通知（`AN_GrabContact` / `AN_GrabDamage` / `AN_GrabLoopStart` 双路探测）；清理 `docs/01`、`docs/03` 中被合并的错行；补 `BPI_CameraDirector.PlayKnockdownFOV`（2 → 3）、`docs/11` 敌人导航图数据表名更正为 `DT_EnemyReactions`、补 `docs/01` 特效层说明（`BPC_Effect` / `BPI_Effect.PlayEffect` / `E_EffectType` / `ST_EffectData` / `DT_Effects`）、`docs/12` 标注当前总数 137。接口数保持 137 | 作者  |
| 2026.12.03 | 武器刀光迁移到特效层 | 删除 `BPI_WeaponBase.SetTrailActive`（`BPI_WeaponBase` 3 → 2）；`BPI_Effect` 新增 `SetEffectActive(E_EffectType, bool)`（`BPI_Effect` 1 → 2），用于开合武器刀光等持续 / 两段式特效，与一次性 `PlayEffect` 区分；`ANS_WeaponTrail` 改调 `BPI_Effect.SetEffectActive`，不再直接操作武器，武器只提供挂接 Socket；接口总数保持 137（WeaponBase −1、Effect +1，净变化 0） | 作者  |
| 2026.12.5 | 规范与总纲两个新模块 | 规范新增第 9 条「中间变量」：命名一律为 `middle + 类型`（`middleDistance` / `middleTargetActor` / `middleRowName` 等），作为事件图表内部的中间变量、作用等同函数局部变量，只用于同一条事件节点链传值；必须先定义后使用，分支赋值要落在分支内部且在该分支读取之前，禁止依赖上一次事件留下的值；禁止跨异步节点使用（Delay / `PlayMontage` 的 `OnCompleted` / `Set Timer by Event` 之后必须在回调内重新取值）；中间变量不承担状态表达，跨帧记忆一律走成员变量 + 接口读写。总纲新增「事件分发器」模块，逐条列出 `OnDamageApplied`（`E_HitOutCome` / `E_HitDirection`，来源 `BPC_Attribute`）、`OnHealthChanged`（无参，`BPC_Attribute`）、`OnPostureChanged`（无参，`BPC_Attribute`）、`OnPerfectBlock`（`Vector3` HitPoint，`BPC_Combat`）、`OnPerfectDodge`（`Vector3` HitPoint，`BPC_Combat`）、`OnMontageEnd`（无参，`BPC_AttackTrace`）的名字、输入、来源蓝图类与作用，并附三条硬约束（只允许来源蓝图广播 / 改签名会静默断开旧绑定 / 互不相干的表现不塞进同一分发器）；同时注明 `OnAttackWindow` / `OnKnockDownLoopStarted` / `OnGrabContact` / `OnGrabDamage` / `OnGrabLoopStarted` 是动画通知调用的接口函数、不属分发器；目录追加「总纲」锚点；分发器与中间变量都不占接口计数，接口数保持 133 | 作者  |
| 2026.12.5 | 特效层 | 新增独立特效组件 `BPC_Effect` + 接口 `BPI_Effect`，所有 Character 统一挂载；新增参数化接口函数 `PlayEffect(E_EffectType, Vector3, bool, SceneComponent, Name)`（接口 +1，合计 133 → 134）；新增 `E_EffectType` 枚举（`HitSpark` / `DeathDissolve` / `ExecutionBurst` / `SweepDust`）、`ST_EffectData`（`EffectAsset` / `bAttachDefault` / `LifeSpan`）与 `DT_Effects` 数据表；特效资产与播放规则统一由数据表驱动，调用方只传类型、不传资产引用（避免跨组件 Cast 具体蓝图）；特效层只执行生成与生命周期，不判断生死 / 状态 / 距离；刀光（两段式持续特效）迁移与命中火花接入待后续 | 作者  |
| 2026.12.5 | 玩家死亡 UI 与重开闭环 | 死亡 UI 全链路落地：新建 `WBP_DeathScreen`（`YouDiedText` / `PromptText` + `FadeIn` 淡入动画）与接口 `WBPI_DeathScreen.ShowDeath()`；新建 `BPI_PlayerController`（`ShowDeathScreen` / `RestartGame`；重开函数原定名 `RestartLevel` 因与 UE 内置重名改为 `RestartGame`）；`BPC_Combat` 在死亡蒙太奇 `On Completed` 委托上 `GetPlayerController` → Cast To `BPI_PlayerController` → `ShowDeathScreen()`（含蒙太奇未完成的兜底判定）；`BP_PlayerController.ShowDeathScreen` 内 `Create Widget` → `AddToViewport` → 经 `WBPI_DeathScreen` 消息调 `ShowDeath()` → `SetInputMode(UI Only)` → `SetKeyboardFocus`，`bDeathScreenShown` 守卫防重；`WBP_DeathScreen` 重写 `OnKeyDown`（任意键）→ `BPI_PlayerController.RestartGame()` → `OpenLevel(L_Start)`（含重复重启守卫）；修复「重开后输入失灵」：`BP_PlayerController.BeginPlay` 无条件 `SetInputMode(Game Only)` + `SetFocusToGameViewport`，保证 Slate 焦点与输入模式回游戏视口；接口数 134 → 137（`BPI_PlayerController` +2、`WBPI_DeathScreen` +1） | 作者  |
| 2026.12.5 | 死亡溶解特效 | 新增 `BPI_Effect.StartDissolve(float Duration)` 接口函数（接口数 137 → 138）；`BPC_Effect` 负责玩家与敌人骨骼网格体的溶解驱动：死亡蒙太奇完成后，对 Mesh 各材质槽创建 MID，逐帧驱动材质与 Niagara `NS_Dissolve` 的 `Dissolve` 参数（1→0），灰尘只在溶解边缘出现，溶解完 `Deactivate` 并销毁组件；`BPC_Combat`（玩家）与 `BPC_AttackTrace`（敌人）在死亡蒙太奇 `On Completed` 处分别调用，敌人溶解完销毁 Actor，玩家尸体保留并与死亡 UI 对齐；接口 +1，合计 138 | 作者  |
| 2026.12.5 | 受击 / 格挡特效接入 | 新增【接口】`BPI_Effect.PlayEffectByTransform(E_EffectType, FTransform)`：世界位置 + 朝向瞬发特效，与附着式 `PlayEffect` 分工（接口数 138 → 139）；`E_EffectType` 末尾追加 `BlockSpark` 与空值保护 `None`（`PerfectBlockSpark` / `GuardBreakSpark` 暂缓）；`DT_Effects` 新增 `HitSpark` / `BlockSpark` 行；`BPC_Combat`（玩家攻击）与 `BPC_AttackTrace`（敌人攻击）的命中分支改为由攻击方按 `BPI_Attribute.ReceiveDamage` 返回值分流选特效：完美闪避 / 无敌帧不播、`Blocked` → `BlockSpark`、其余 → `HitSpark`，位置与朝向经 `Make Transform(ImpactPoint, ImpactNormal→Rotator)` 传入；受击 / 格挡特效链路已联通 | 作者  |
| 2026.12.6 | AI 听觉感知与奔跑脚步声 | 新增 `E_SenseType` 枚举（`None` / `Sight` / `Hearing`，`Enemy/Enum`）；`BPI_AI` 新增【接口】`AI_HandleHearing(Target, Sensed)`（9 → 10，合计 140）；`BPC_AI` 新增 `HeardActors`（`Map<Actor, Float>`）与 `HeardMemory`，`PickTarget` 改为三层优先级：视觉（取最近）> 听觉（取时间最近、按 `HeardMemory` 过期清理）；`AIC_EnemyBase` 配置 Hearing 感知（`Detect Enemies Only`）并在 `On Target Perception Updated` 按 `E_SenseType` 分流（视觉分支在前、听觉在后）；玩家侧 `BP_Player` 在 Locomotion 且速度达标时 `Report Noise Event`（Loudness 0.5 / MaxRange 1200 / Tag "Footstep"）；感知优先级规则：受击 > 视觉 > 听觉，视觉与听觉同层取时间最近 | 作者  |
| 2026.12.7 | 受击感知 | 新增【接口】`BPI_AI.AI_HandleHit(AttackerActor)`（10 → 11，合计 141）；`BPC_AI` 新增 `HitTarget` / `HitTargetTime` / `HitMemory`（5s），受击记忆与听觉同构：`AI_HandleHit` 写入目标 + 刷新时间戳；`PickTarget` 扩为三层优先级——受击（带记忆，最高）> 视觉（最近）> 听觉（时间最近），各层按各自记忆时长自动过期清理，不再一次性消费 `HitTarget`；`BPC_Combat` 命中后经 `BPI_EnemyBase.GetAIComponent` → `BPI_AI.AI_HandleHit(玩家)` 通知受击来源；受击后敌人由 Chase 朝向自然面向玩家（不单独做转身逻辑）；仅玩家攻击敌人触发，敌人攻击玩家不触发 | 作者  |
| 2026.12.7 | 冲刺斩穿刺效果 | 新增敌人冲刺斩穿刺支持：`ANS_PierceWindow`（{动画通知}，放置于冲刺斩蒙太奇的攻击窗口期间）；`BPI_CharacterBase` 新增【接口】`GetCapsuleComponent()`（11 → 12）；`BPI_Combat` 新增【接口】`SetPierceWindow(bool)`（12 → 13）；`BPC_Combat` 实现穿刺窗口：开启时玩家胶囊体对 `Enemy` 物体通道设为 `Ignore`，可穿过敌人；冲刺斩 Box Trace 继续执行多目标判定，各敌人仅结算一次伤害；冲刺结束后恢复胶囊体对 `Enemy` 通道的 `Block`；墙壁、地面等环境碰撞不受影响；冲刺窗口被打断或受击/击倒时自动关闭；接口数：`BPI_CharacterBase` 11 → 12，`BPI_Combat` 12 → 13，合计 141 → 143 | 作者  |
| 2026.12.8 | 敌人巡航系统与移动速度控制 | Idle 巡航链路落地：新增 `BP_PatrolRoute`（`Code/Actors/PatrolRoute`，有序巡逻点 SceneComponent 数组，编辑器可配）与 `BPI_PatrolRoute` 接口（`GetPatrolPoint` / `GetPatrolPointCount`，+2）；`BPI_AI` 新增【接口】`AI_GetPatrolRoute` / `AI_HandlePatrolIndex` / `AI_ClearPatrolIndex`（11 → 14），`BPC_AI` 维护 `PatrolRoute` / `PatrolIndex` / `PatrolDirection`，黑板新增 `InterestPoint`（Vector）与 `PatrolIndex`（Integer）；`BPI_EnemyBase` 新增 `GetPatrolRoute`（2 → 3），`BP_EnemyBase` 增加 Instance Editable 的 `PatrolRoute` 变量供关卡逐实例指定；行为树新增 `BT_EB_Patrol` 子树与 `BTT_UpdatePatrolPoint`（按索引取点 → 写 `InterestPoint` → MoveTo + Wait 循环，感知/受击自动中断，目标丢失后从当前 `PatrolIndex` 续巡）；移动速度分层：`BPI_Motor` 新增 `SetMoveSpeed`（9 → 10），巡航与追击分速（`BP_EnemyBase` 控制 `MaxWalkSpeed`），`BTS_UpdateAIState` 以 `InterpSpeed` 平滑转向；接口数 143 → 150（BPI_PatrolRoute +2、BPI_AI +3、BPI_EnemyBase +1、BPI_Motor +1） | 作者  |
| 2026.12.12 | 敌人攻击决策检查玩家 Exec | `BTS_UpdateAIState` 进入 Attack 前新增前置检查（EXEC-01）：目标实现 `BPI_Player` →【接口】`GetActionStateComponent` → Cast To `BPI_ActionState` →【接口】`GetActionState() == E_ActionState.Exec` 时跳过 Attack、保持 Chase，处决结束自动恢复；`TargetActor` 有效性复用 Chase 入口③的既有判断、不重复添加；只挡 `Exec`，其他状态（Guard / Dodge 等）保持现有行为；全程走接口消息、不 Cast `BPC_ActionState` 具体类；不新增接口、不改 `E_ActionState`，接口数保持 150；PIE 验收三条（玩家正常攻击时敌人照打 / 玩家 `Exec` 期间不出招 / 处决结束恢复正常决策）通过 | 作者  |
| 2026.12.13 | 敌人破防重击 Crush | 新增第 4 招 `Crush`（破防重击，AI 招式扩展第一招）：`Montage_E_G_Crush`（`ANS_AttackWarning` 前摇预警 + `ANS_Enemy_AttackWindow` 单段判定）；`E_AttackType` 末尾追加 `Crush`（现 4 值：`Common` / `Sweep` / `Lunge` / `Crush`）；`DT_EnemyAttacks` 新增 `Crush` 行（`DamageRate`≈0.85、`PoiseDdamageRate` 2.0~2.5、`HitStop`≈0.09、原地无位移）；选招采用「自定义 BTD 只读查询」：新建 `Enemy/AI/Decorator/BTD_TargetGuarding`（父类 `BTDecorator_BlueprintBase`，`PerformConditionCheckAI`：读黑板 `TargetActor` →【接口】`GetActionStateComponent` → Cast To `BPI_ActionState` →【接口】`GetActionState() == Guard`；Observer Aborts=None，只读不写、不加黑板键）；`BT_EnemyBase` Selector 在 Sweep 分支之前插入 Crush 分支（`BTD_TargetGuarding` + 距离 ≤200 + Cooldown 6s → `BTT_EnemyAttack(RowName="Crush")`）；玩家格挡中且距离 ≤200 时优先出破防招，高削轫打穿格挡走 `BreakPoise` → `HandleGuardBreak`（约 1.1s 惩罚），完美格挡仍免伤 + 清 CD + 反击窗口；`BTS_UpdateAIState` 零改动（初稿「BTS 写黑板布尔」方案经拍板否决）、黑板零新增、无新接口，接口数保持 150 | 作者  |
| 2026.12.13 | C++ 模块启用（混合试点） | 工程由纯蓝图转为「蓝图 + C++ 混合」：新增 `Source/` 模块骨架（`ActProject.Target.cs` / `ActProjectEditor.Target.cs` / `ActProject.Build.cs` / 模块 `ActProject.h` / `ActProject.cpp`，UE 5.8），`.uproject` 增加 `Modules` 段（`ActProject` / `Runtime` / `Default`，按规范由用户手动改）；首个 C++ 试点类 `UBTDecorator_DistanceThreshold`（`Source/ActProject/AI/`，继承 `UBTDecorator_BlackboardBase`，选黑板浮点距离键判断 `<= Threshold`，`CalculateRawConditionValue` 只读黑板、零蓝图接口依赖）；命令行 UBT 编译通过（`Result: Succeeded`），待编辑器 BT 挂载验证；规范新增第 10 条「AI 执行边界：不直接编辑蓝图资产」——AI 不通过 unreal-mcp 或任何自动化方式编辑 `.uasset`，蓝图 / 数据表 / 枚举 / 蒙太奇 / 结构体 / 动画通知一律由人手动建，任务包蓝图步骤写成编辑器人工指引，回报不得声称「已连线 / 已修改蓝图」；`docs/tasks/README.md` 通用规范同步第 6 条同口径约束；C++ include 约定：模块内头文件一律「双引号 + 相对自身目录最短路径」（UBT include 根为 `Source/`，带子目录前缀会解析失败 C1083）；接口数不变，保持 150 | 作者  |
| 2026.12.13 | AI 招式扩展设计复核 | `docs/16-atk-expand-design.md` 第 0 节补充 Slam 触发角度、选招优先级与预警范围建议；ATK-02 待立项，未改接口或资产。 | 作者 |
| 2026.12.13 | C++ 试点跑通 · 项目转混合 | 试点链路验收通过：`UBTDecorator_DistanceThreshold` 在编辑器 BT 中成功挂载并进入 PIE 验证（C++ 类视图可见、分支 Add Decorator 出现「Distance <= Threshold」、行为与内建距离装饰器一致）；同日产出过渡方案 `UBTD_TargetGuarding`（反射桥接版，`FindFunction` + `ProcessEvent` 调蓝图接口消息，等价蓝图层「ActionState == Guard」判定）；据此**项目正式转为「蓝图 + C++」混合开发**：后续逻辑优先 C++（Decorator / Task / Service / 组件），蓝图只作资产与配置层，AI 不直接编辑 `.uasset`（规范第 10 条）；`docs/00-ai-onboarding.md` 已同步项目状态与 C++ 约定（模块路径、编译命令、include 铁律、反射桥接脆弱点、接口计数基线 150）；接口数不变，保持 150 | 作者  |
| 2026.12.14 | 敌人环身震地 Slam 与转向重构 | 落地第 5 招 `Slam`（环身震地，360° 绕背惩罚，AI 招式扩展第二招 / `ATK-02`）：新增蒙太奇 `Montage_E_G_Slam`（`Content/Enemy/Animation/Montage/Slam/`）；`E_AttackType` 末尾追加 `Slam`（现 5 值 `Common` / `Sweep` / `Lunge` / `Crush` / `Slam`，具体序列需在编辑器核对）；`DT_EnemyAttacks` 新增 `Slam` 行（数值以编辑器为准）；**新增 C++ 装饰器 `UBTDecorator_TargetOffAngle`**（`Source/ActProject/AI/`，只读黑板 `TargetActor`，取自身 Forward 与指向目标水平方向的夹角，> 阈值（默认 60°）判定侧后方，只读不写、无黑板键）；**新增 C++ 任务 `UBTT_FocusOnTarget`**（`Source/ActProject/AI/`，逐帧 `RInterpConstantTo` 把自身旋转对准黑板目标，带容差 / 超时兜底，只读不写）；**转向重构**：`BTS_UpdateAIState` 移除每帧 `InterpSpeed` 转向（原逻辑会在进攻击前强制面向目标，使 `TargetOffAngle` 永远判不出侧后、`Slam` 永不触发），改由攻击分支前置 `BTT_FocusOnTarget` 显式对准；`BT_EnemyBase` 攻击 Selector 分支顺序 `Crush → Slam → Sweep → Common`（`Slam` 分支不放 `BTT_FocusOnTarget`，保留侧后判定窗口）；`BPC_AttackTrace` 增加 Slam 全向判定（开窗偏移=0、覆盖半径，构造需在编辑器核对）；资产与行为树由用户在编辑器手动完成、C++ 由 AI 产出并编译；无新增接口，接口数保持 150 | 作者  |
| 2026.12.17 | 玩家背刺处决设计定稿 | `docs/14-backstab-design.md` 按用户确认完成：沿用 `BP_Player` 的 `TryEnterState(Exec) → GetExecuteTarget（前方通道最近命中，遮挡行为不变）→ BPI_Combat.DoExecution(TargetActor)`；Combat 初级过滤只判有效敌人 / 存活，新增【内部函数】`JudgeExecuteType` 先判正常倒地处决，再判背刺，均不成立返回 `E_ExecutionType.None`；新增蓝图枚举 `E_ExecutionType`（`Code/Enum/E_ExecutionType`，CharacterBase 层枚举；`None` / `Normal` / `Backstab`），背刺条件为普通敌人 + `AIState == Idle`（Idle 即无目标）+ 背后半角 <60° + 水平距离 ≤200cm；暂不判高度差、玩家朝向或扩展范围检测；背刺必杀普通敌人、精英暂不开放；使用 `DT_Executions.Backstab` 点名行与 `Montage_Stealth_Applier` / `Montage_Stealth_Applyee`；由 `AN_GrabDamage` 攻方打击帧触发，设计为双路扩展并新增【接口】`BPI_Combat.OnGrabDamage()`（未来实施后接口预计 150 → 151，**当前总览仍为 150**）；复用处决 FOV / 双方顿帧 / 局部慢速，完全静默，不主动报告噪声；只完成设计，资产与接口待人工实施 | 作者 |
| 2026.12.19 | 处决伤害接入与处决 / 死亡物理收尾统一 | 玩家发起处决的打击帧伤害落地：`BPI_Execution` 新增【接口】`OnGrabDamage()`（`BPC_Combat` / `BPC_AttackTrace` 双端实现），`BPI_AttackTrace.OnGrabDamage()` 移除，`AN_GrabDamage` 从「敌人 `AttackTrace` 专用」改为统一走 `BPI_Execution.OnGrabDamage`（沿用 `AN_GrabLoopStart` 的既有双路探测：先 `GetAttackTraceComponent`、为空再 `GetCombatComponent`，Cast 目标为接口 `BPI_Execution`，不再按 Owner 的 `BPI_EnemyBase` / `BPI_Player` 分叉）；`BPC_Combat` 只对本次有效的处决 / 背刺演出实例响应（判型为 `Backstab`、目标有效且存活、单次结算守卫防重），经目标 `BPI_CharacterBase.GetAttributeComponent` → `BPI_Attribute.ReceiveExecutionDamage(1.0)` 结算，不在通知里重复播死亡 / RagDoll / 溶解；判型沿用【内部函数】`JudgeExecuteType`（正常倒地处决优先 → 背刺 → `None`）与 `E_ExecutionType`，`DT_Executions.Backstab` 行（`Montage_Stealth_Applier` / `Montage_Stealth_Applyee`）已就绪。处决致死物理收尾收敛为一条链：处决死亡类型改用 `E_DeathType.Execution`（**不再借用 `None` 的空值保护语义**，`None` 仍只表示「无 / 未设置」），其死亡动画绑定置空，处决死亡不参与正常死亡动画分派；`AN_DeathToRagdoll` 泛化为两端通用通知（死亡蒙太奇与处决受方蒙太奇共用，具体蒙太奇以编辑器为准），通知链统一走 `CharacterBase`（守卫 `IsDead`，非致死的投技 / 普通演出空跑；`StartRagdoll` 切物理、`PlayDeadEffect` 播死亡特效并按定时销毁），**不再新增专用通知**；普通死亡与处决死亡共用同一收尾口，攻击者 `HandleExecutionCompleted` 在受害者已死时只清处决记录、不得重播死亡蒙太奇或重复溶解；`BPC_AI` / `BT_EnemyBase` / `BTT_PlayEnemyDeath` 的死亡分支随 `E_DeathType.Execution` 与空死亡动画调整，处决死亡不再依赖行为树每帧轮询去播死亡蒙太奇。接口数（已按编辑器「我的蓝图 → 函数」面板核实）：`BPI_Execution` 4 → 5（新增 `OnGrabDamage`）、`BPI_AttackTrace` 9 → 8（移除 `OnGrabDamage`）、`BPI_CharacterBase` 12 → 15（新增 `GetEffectComponent` / `PlayDeadEffect` / `StartRagdoll`）、`BPI_Combat` 13 不变，合计 **150 → 153**；本次只同步历史模块，接口总览与各模块文档（`docs/01` / `03` / `06` / `12` / `14`、`docs/tasks`）由后续同步任务按本行更新。资产侧由用户在编辑器手动完成并已跑通（处决伤害与处决致死物理收尾）；玩家与敌人统一按 `PlayDeadEffect` 定时销毁（**玩家不再保留尸体**），死亡 UI 弹出与销毁的先后、销毁时长以编辑器为准 | 作者 |
| 2026.12.19 | FX-00 两套 Niagara 特效资产落地 | 补齐 `E_EffectType` 中两个「有枚举值、无资产」的空位（`FX-01` 的阻塞前置），新增且仅新增 4 个资产：`/Game/Code/VFX/Execution/NS_ExecutionBurst` + `M_ExecutionBurst`（爆发材质：`MSM_Unlit` + `Additive`，贴图复用 `/Game/Code/Textures/Realistic_VFX_Textures/T_Impact_Flare`）、`/Game/Code/VFX/Sweep/NS_SweepDust` + `M_SweepDust`（扬尘材质：`MSM_Unlit` + `Translucent`，贴图复用 `/Game/Code/Textures/Infinity_VFX_Texture/Smoke/T_smokeSingle_01`），两者均只引用工程内贴图、无插件 / Marketplace 路径。`NS_ExecutionBurst` = 3 个 GPU Sprite 发射器（`ExecutionAfterglow` / `BurstCore` / `BurstShards`），`Loop Behavior = Once`、`Loop Duration` 0.8s、`bLocalSpace = true`、`FixedBounds` ±100cm，峰值 12+42+16 = 70 粒子（≤120），径向 outward 360~500cm/s + 前冲 50/55/28cm/s（局部 +X = 前向），BurstCore 尺寸 26~46、Lifetime 0.28~0.37，Afterglow 尺寸 80~130、Lifetime 0.55~0.72（余波淡出）；`NS_SweepDust` = 2 个 GPU Sprite 发射器（`SweepMist` / `SweepGrit`），同样 `Once` + 0.8s + 局部空间，`SweepMist` 用 `BoxLocation` 24×150×10、Z 偏移 10cm（贴地扇面沿局部 Y 展开），`SweepGrit` 另加 `GravityForce` −280cm/s²，峰值 24+16 = 40 粒子（≤80）。两系统均不依赖 Socket / Skeletal 采样，可在任意世界位置独立 `SpawnSystemAtLocation`；编译状态 `UpToDate`、0 error。已知遗留：5 条「GPU 发射器 + 动态边界」Warning（`Calculate Bounds Mode` 仍为 `Dynamic`，建议在发射器 Bounds 改为 `Fixed`，`FixedBounds` 已填），以及 `SweepMist` 横向扇面 150cm 压在规格下限 150~250cm。本行同时确认 `FX-00` / `FX-01` 的资产阻塞解除；**不改** `DT_Effects`（仍 3 行）/ `E_EffectType`（仍 7 值）/ `ST_EffectData` / `BPC_Effect`（四个受保护资产开工前后 SHA256 一致），查表补行与调用点接入仍属 `FX-01`；不新增接口，接口数保持 **153**。资产由 Aura 在编辑器内产出，AI 侧只出规格并用 RemoteControl / unreal-mcp 做只读核对 | 作者 |

---

## 目录

- [总纲](#总纲)
- [计划](#计划)
- [规范](#规范)
- [接口总览](#0接口总览)
- [CharacterBase](docs/01-character-base.md)
- [Player](docs/02-player.md)
- [EnemyBase](docs/03-enemy.md)
- [WeaponBase](docs/04-weapon.md)
- [其他独立接口](docs/05-independent-interfaces.md)
- [玩家侧动画通知与职责](docs/06-animation-notifies.md)
- [敌人受击状态机](docs/07-enemy-hit.md)
- [完美闪避与无敌帧](docs/08-perfect-dodge.md)
- [完美格挡](docs/09-perfect-block.md)
- [其他功能实现](docs/10-misc-features.md)
- [运行导图](docs/11-run-maps.md)
- [校对差异清单](docs/12-audit.md)
- [玩家背刺处决设计](docs/14-backstab-design.md)
- [AI 招式扩展设计](docs/16-atk-expand-design.md)

## 总纲

> 本节是全项目的事件分发器清单。分发器属于【事件】，不占接口计数；只允许「来源」一列写明的蓝图广播，其余模块一律只订阅、不广播。

### 事件分发器

| 名字                 | 输入                                                        | 来源（蓝图类）           | 作用                                                                         |
| ------------------ | --------------------------------------------------------- | ----------------- | -------------------------------------------------------------------------- |
| `OnDamageApplied`  | `E_HitOutCome`（HitOutCome）、`E_HitDirection`（HitDirection） | `BPC_Attribute`   | 受击 / 格挡 / 破韧结算完成时广播，`BPC_Combat` 与 `BPC_AI` 订阅后分流受击处理；完美格挡、完美闪避、无敌帧、死亡不触发  |
| `OnHealthChanged`  | /                                                         | `BPC_Attribute`   | 生命值变化后广播，供 HUD 等 UI 层刷新血量                                                  |
| `OnPostureChanged` | /                                                         | `BPC_Attribute`   | 架势值变化后广播，供 HUD 等 UI 层刷新架势条                                                 |
| `OnPerfectBlock`   | `Vector3`（HitPoint）                                       | `BPC_Combat`      | 完美格挡判定成功时广播，参数为命中点，供表现层放置火花与震屏；与 `OnDamageApplied` 相互独立                    |
| `OnPerfectDodge`   | `Vector3`（HitPoint）                                       | `BPC_Combat`      | 完美闪避判定成功时广播，供反击窗口与慢速奖励表现；与 `OnDamageApplied` 相互独立                          |
| `OnMontageEnd`     | /                                                         | `BPC_AttackTrace` | 敌人攻击 / 倒地蒙太奇播放结束后广播，用于结束当前 BT Task；**需在编辑器核对：实际名称可能为 `OnMontageFinished`** |

> **三条硬约束：**
>
> ① 广播方只有「来源」一列写明的蓝图；求值方只订阅，不广播，避免同一事件被两处触发。
> ② 改分发器签名会让所有旧绑定**静默断开**，编辑器不报错，表现是「反馈全部消失」——改完必须进 `BeginPlay` 确认绑定线还在。
> ③ 互不相干的表现不要塞进同一个分发器：完美格挡 / 完美闪避各自独立，禁止为了省一个分发器去改 `OnDamageApplied` 的签名。

> **不属于事件分发器、但由动画通知直接调用的接口函数**（走 `BPI`，占接口计数，见 `docs/06-animation-notifies.md`）：
> `BPI_Combat.OnAttackWindow(bool)`、`BPI_AttackTrace.OnAttackWindow(bool)`、`BPI_AttackTrace.OnKnockDownLoopStarted()`、`BPI_AttackTrace.OnGrabContact()`、`BPI_Execution.OnGrabDamage()`（2026.12.19 起统一入口，`BPC_Combat` / `BPC_AttackTrace` 双端实现；原 `BPI_AttackTrace.OnGrabDamage` 已移除）、`BPI_AttackTrace.OnGrabLoopStarted()`、`BPI_CharacterBase.StartRagdoll()`（由 `AN_DeathToRagdoll` 调用）。

---

---

# 注：

```
接口名与其实现的组件名相同
```

---

---

## 规范

> **这一节是硬规则清单。** 写蓝图之前先过一遍 —— 不符合的要么改代码，要么先改本节，**不要在代码里开特例**。
>
> 分层职责的深度展开另见 [6，写蓝图时的三条硬规矩](#6写蓝图时的三条硬规矩)。

### 1）调用边界：跨组件只能走接口

```
① 一个蓝图只能通过目标组件实现的 BPI 接口调用它
   不能 Cast To 具体组件蓝图，再调它的内部函数

② Cast 的目标一律是基类接口（BPI_CharacterBase），不 Cast To BPI_Player
   → 敌人挂同一套动画通知也不用改

③ 组件自己的内部函数（【内部函数】）对外一律不可见
   需要外部调用 → 先在 BPI 里加方法，再在组件里实现

④ 数据的读取与写入同样走接口
   例：LastGuardEndTime 只能通过 BPI_ActionState.UpdateGuardCD / ClearGuardCD 修改
       外部直接写变量会让 CD 逻辑分叉到两处

⑤ 跨组件链路要沿既定的中转走，不要抄近道
   例：BPC_Combat 不直接碰 BPC_CameraDirector
       走 CombatFeedBack → BPI_CameraDirector

⑥ 战斗反馈由「攻击方」发起，镜头一律是玩家的
   攻击方（玩家或敌人）调 PlayHitFeedback
   → BPC_CombatFeedBack 无条件取玩家 CameraDirector → 震屏永远作用在玩家镜头
   ⚠️ 这是「单玩家视角」的有意简化：敌人打玩家被格挡时，震屏是敌人发起、震玩家
      如果以后出现敌人打敌人 / 双人模式，反馈会路由到玩家镜头产生错乱，
      届时改成「取受击方的视角/指定观察者」
```

**反例：**

```
✗ BPC_Combat → Cast To BPC_CameraDirector → 直接 PlayPerfectBlockCloseUp
✓ BPC_Combat → BPI_CombatFeedBack.PlayHitFeedback → BPI_CameraDirector.PlayPerfectBlockCloseUp
```

### 2）函数类型：四种标注，缺一不可

**文档与蓝图里提到函数时，必须能一眼看出它属于哪一类：**

| 标注 | 含义 | 占接口计数 |
| --- | --- | --- |
| **【接口】** | 定义在 `BPI_xxx` 里，跨组件调用必须走它 | ✅ |
| **【接口实现】** | `BPC_xxx` 里实现某个 `BPI` 函数 | ✅（归接口） |
| **【内部函数】** | 组件自己的函数，外部不可调用 | ❌ |
| **【事件】** | 分发器 / 自定义事件 | ❌ |
| **【引擎 API】** | UE 自带节点 | ❌ |

**⭐ 「接口数 101」只统计【接口】，其余三类都不计。**

### 3）组件实现约束

```
① ActorComponent / SceneComponent 蓝图里不能用 Timeline 节点
   Timeline 依赖 UTimelineComponent 作为成员，而 Add Component(Timeline)
   只在 Actor 蓝图里提供
   → 组件内需要插值的一律用 TickComponent 手动推进
   → Set Timer by Event 在组件里可用，不受此限制

② 组件内做插值时，时间源用 Get Game Time in Seconds
   不要用 Tick 的 DeltaTime 累加 —— 顿帧会把该 Actor 的 DeltaTime 压到 0

③ 组件的 Tick 只在必要时开启，用完立刻关
   常开的 Tick 组件越多，帧预算越难控
```

### 4）时间与缩放

```
① 只慢敌人用 SetCustomTimeDilation，不用 SetGlobalTimeDilation
   GlobalTimeDilation 会一并拖慢 Set Timer 的游戏时间
   → 反击窗口、CD 的计时全部变长

② 任何时间缩放都必须有恢复入口
   开缩放时 Clear and Invalidate Timer，恢复时显式 Set 回 1.0
   → 否则重复触发会叠加，或永久停在慢速

③ 顿帧只作用于单个 Actor
   需要「双方都停」时，双方各调一次 PlayHitStop(Self, 时长)

④ 顿帧与慢速必须串行，不能同时开
   同时开的话慢速期间的时间膨胀被顿帧覆盖，慢速时长会被拉长

⑤ 「开始 / 结束」两段式的机制，收尾一律由发起方计时，不单独开接口
   PlayEnemySlowMo(Scale, Duration)       → Timer → RestoreSlowMo()
   PlayPerfectDodgeStartSound(Duration)    → Timer → PlayPerfectDodgeEndSound()
   收尾函数做成【内部函数】，不暴露到 BPI
   → 外部只需要「发起」，不需要也拿不到「收尾」

⑥ 音效接口与时间接口分离，一个接口只做一件事
   PlayEnemySlowMo 只管时间膨胀，不播任何音效
   → 否则共用它的另一个机制（完美格挡）会误播别人的音效

⑦ 全体敌人慢速与单体慢速必须使用不同接口
   PlayEnemySlowMo 只用于完美格挡 / 完美闪避奖励，作用对象是全体敌人
   PlayLocalSlowMo(OtherActor, Scale, Duration) 只用于击倒 / 处决等局部打击感，
   负责同时安排受击者与攻击者两个 Actor 的局部慢速
   → 禁止用 PlayEnemySlowMo 替代局部时间膨胀，避免影响无关敌人
   → 单体执行拆分为 ApplyLocalSlowMo(Scale, Duration)（外部只走它），
     由 PlayLocalSlowMo 内部派发，避免 OtherActor ↔ Self 递归调用

⑧ 顿帧与局部慢速必须串行
   ApplyLocalSlowMo 若发现目标仍在 HitStop 窗口内，只记录待执行参数并立即结束当前函数
   BPC_CombatFeedBack Tick 在 GetGameTime >= HitStopEndTime 后启动待执行慢速
   → 不新增“是否正在顿帧”布尔，统一用 HitStopEndTime 判断
   → 待执行慢速必须由发起方组件自动消费并清空，不能依赖外部再次调用
   → 恢复时必须还原到慢速前保存的原始 Dilation，禁止把减速后的值当新的原始值
```

### 5）位移与冲量

```
① 单体位移用 AddImpulse(bVelChange = true)
   不要用 Launch Character —— 它会强制切到 MOVE_Falling，
   后续 IsFalling 判定、空中动画全部被误触发

② 水平与垂直冲量必须分开处理
   不分开的话，近身撞人时上挑的垂直分量会被水平位移吞掉
   （详见 8-5）

③ 位移窗口由动画通知（ANS_Move）开合，不由 Combat 直接调
   → 前摇不会提前滑出去
```

### 6）状态表达

```
① 一个状态只用一个变量表达
   不要同时用 bool + enum / 两个 bool 描述同一件事
   → 只要有一条路径忘了同步，就会出现「标志位说没在做、枚举停在中间」
   → 这种 bug 不报错，只能靠读代码发现

② 能从别的量算出来的，不要额外存 bool
   bGuardOnCooldown = (Now - LastGuardEndTime) < GuardCD
   → 不存 bGuardOnCooldown 本身

   项目实例：bPoiseBroken 已删除
   ReceiveDamage 直接透传 TakeDamage 的返回值（IsBroken 输出）
   → 韧性扣除与破韧判断都在函数内部，成员变量只写不读就是死重量

③ 枚举新值一律追加在末尾，不插中间
   插中间会让已保存的枚举值全部错位，而且不报错
```

### 7）依赖方向

```
① 状态层（BPC_ActionState）不引用任何其他组件
   只管 CurrentState、bCanCancel 和转场规则

② 通用组件（BPC_Attribute，敌人也有）不反向依赖玩家特有组件（BPC_Combat）
   → 「启动格挡 CD」放在 Player 侧入口，Combat 只提供接口

③ 伤害规则全部收在 BPC_Attribute
   无敌、完美格挡、完美闪避、减伤、削轫、破韧都在这一个地方判定

④ 判定与表现分离
   Attribute 判定 + 广播带位置 → Combat 收尾 + 转发反馈
   Attribute 不生成粒子、不震屏、不播音效
```

### 8）文档约定

```
① 接口函数清单以蓝图编辑器「我的蓝图 → 函数」面板为准
   不要直接 grep .uasset —— name table 会保留已删除函数的 FName

② 每个函数必须标注类型（见本节 2）
③ 每次设计变更同时更新「历史」表与「10，校对差异清单」
④ 接口数变化必须同步「0，接口总览」与本节的统计口径
```

---

### 9）中间变量

```
① 命名一律为 middle + 类型
   middleDistance / middleTargetActor / middleHitOutCome / middleRowName
   → 名字本身要能读出类型，禁止 middleA / middleTemp / middle1 这类含糊命名

② 用途：事件图表内部的中间变量，作用等同函数的局部变量
   只用于同一条事件节点链内部传值，不做跨事件、跨函数、跨蓝图的共享状态

③ 必须先定义后使用
   任何分支读取 middle 变量之前，本事件必须先对它赋值
   → 分支各自赋值时，赋值必须落在分支内部、且在该分支的读取语句之前
   → 禁止依赖「上一次事件留下的值」—— 中间变量不保证有初值

④ 禁止跨异步节点使用
   Delay / PlayMontage 的 OnCompleted / Set Timer by Event 等任何异步绑定之后，
   不得继续读异步之前赋的中间值，必须在异步回调内部重新取值
   → 异步期间其他事件可能已改写同一个中间变量，读到的会是被污染的值

⑤ 中间变量不承担状态表达
   需要「跨帧记住」的量一律走成员变量 + 接口读写，不要塞进 middle 变量
   → 参见本节 6）状态表达：一个状态只用一个变量表达
```

### 10）AI 执行边界：不直接编辑蓝图资产

```
① AI（DeepSeek / Composer / Claude）一律不通过 unreal-mcp 或任何自动化方式直接编辑 .uasset：
   蓝图 / 数据表 / 枚举 / 蒙太奇 / 结构体 / 动画通知 等二进制资产的创建与修改，
   一律由人在 UE 编辑器手动完成（unreal-mcp 写蓝图不稳定，接线 / 引脚 / 默认值不可 review）

② AI 的产出边界：
   - 可写：Markdown 文档 / 设计稿 / 执行任务包 / C++ 源码（项目若启用 C++）
   - 不可写：任何 .uasset / .umap / .ini / 工程配置

③ 任务包里的蓝图步骤必须写成「人在编辑器里的操作指引」（节点级 / 面板级描述），
   由用户手动执行；AI 不声称「已连线」，只承诺「已给出可执行的连线步骤」

④ 回报口径：蓝图侧改动回报一律写「待人工执行」或「用户已手动完成」，
   不得声称「AI 已修改蓝图」。接口计数仍以蓝图编辑器面板为准。
```

---

## 0，接口总览

| 接口                       | 目录                                 | 函数数 | 对应实现               |
| ------------------------ | ---------------------------------- | --- | ------------------ |
| BPI_CharacterBase        | Code/Interface                     | 15  | 无（纯接口，所有组件获取的统一入口） |
| BPI_Attribute            | Code/ActorComponent/Attribute      | 21  | BPC_Attribute      |
| BPI_CombatFeedBack       | Code/ActorComponent/CombatFeedBack | 13  | BPC_CombatFeedBack |
| BPI_Motor                | Code/ActorComponent/Motor          | 10  | BPC_Motor          |
| BPI_Effect               | Code/ActorComponent/Effect         | 4   | BPC_Effect         |
| BPI_WeaponBase           | Code/Weapon                        | 2   | BP_WeaponBase      |
| BPI_GameState            | Code/GameState                     | 3   | 待接入                |
| BPI_Player               | Player                             | 12  | BP_Player          |
| BPI_PlayerController     | Player/PlayerController            | 2   | BP_PlayerController |
| BPI_ActionState          | Player/Component/ActionState       | 12  | BPC_ActionState    |
| BPI_BufferInput          | Player/Component/BufferInput       | 3   | BPC_BufferInput    |
| BPI_CameraDirector       | Player/Component/CameraDirector    | 3   | BPC_CameraDirector |
| BPI_Combat               | Player/Component/Combat            | 13  | BPC_Combat         |
| BPI_LockOn               | Player/Component/LockOn            | 5   | BPC_LockOn         |
| BPI_EnemyBase            | Enemy                              | 3   | BP_EnemyBase       |
| BPI_AttackTrace          | Enemy/Component/AttackTrace        | 8   | BPC_AttackTrace    |
| BPI_AI                   | Enemy/Component/AI                 | 14  | BPC_AI             |
| BPI_PatrolRoute          | Code/Actors/PatrolRoute            | 2   | BP_PatrolRoute     |
| BPI_Execution            | Player/Component/Combat            | 5   | BPC_Combat / BPC_AttackTrace |
| WBPI_DeathScreen         | Player/UI/DeathScreen              | 1   | WBP_DeathScreen    |
| WBPI_PlayerHUD           | Player/UI/PlayerHUD                | 2   | WBP_PlayerHUD      |

合计 153 个接口函数。

> **2026.12.19 变更（处决伤害接入 + 处决 / 死亡物理收尾统一）**：
> - `BPI_Execution` 4 → 5：新增【接口】`OnGrabDamage()`，由 `BPC_Combat`（玩家攻方）与 `BPC_AttackTrace`（敌人攻方）双端实现；`AN_GrabDamage` 统一走它。
> - `BPI_AttackTrace` 9 → 8：原 `OnGrabDamage()` 移除（不再单独占接口）。
> - `BPI_CharacterBase` 12 → 15：新增 `GetEffectComponent` / `PlayDeadEffect` / `StartRagdoll`。
> - 合计 150 → **153**（已按编辑器「我的蓝图 → 函数」面板核实）；「历史」表 2026.12.19 行的接口计数与本节一致。

---

## 计划

> 本模块记录已确认、尚未实施的工作项（截至 2026.12.19）。完成一项后移入「历史」；优先级自上而下。

### 一、近期（零件就绪，优先做）

| #   | 事项                | 说明                                                                                                                                  | 依赖                        |
| --- | ----------------- | ----------------------------------------------------------------------------------------------------------------------------------- | ------------------------- |
| 1   | ✅ 受击 / 格挡特效（已接入）     | `HitSpark` / `BlockSpark` 已接入 `BPC_Combat` / `BPC_AttackTrace` 攻击方命中分流（2026.12.5，`PlayEffectByTransform`）；剩余完美格挡 / 破韧火花：`E_EffectType` 追加 `PerfectBlockSpark` / `GuardBreakSpark` 后同法接入 | Niagara 资产（剩余两个）         |
| 2   | ✅ AI 感知：听觉（已接入）          | `E_SenseType` 枚举（`None` / `Sight` / `Hearing`）；`BPI_AI` 新增【接口】`AI_HandleHearing(Target, Sensed)`；`BPC_AI` 新增 `HeardActors`（`Map<Actor, Float>`）与 `HeardMemory`，`PickTarget` 视觉优先 / 听觉时间最近（2026.12.6 完成）；`AIC_EnemyBase` Hearing 配置 + `E_SenseType` 分流；玩家攻击 / 奔跑脚步 `Report Noise Event` 引怪 | 无                         |
| 3   | ✅ AI 感知：受击（已接入）          | 新增【接口】`BPI_AI.AI_HandleHit(AttackerActor)`；`BPC_AI` 新增 `HitTarget` / `HitTargetTime` / `HitMemory`（5s）；`PickTarget` 三层优先级：受击（带记忆）> 视觉 > 听觉；`BPC_Combat` 命中后经 `BPI_EnemyBase.GetAIComponent` 通知（2026.12.7 完成）；受击后由 Chase 朝向自然面向玩家 | 无                         |
| 4   | ✅ 判定框可视化调试（已接入）          | `BPC_Combat` / `BPC_AttackTrace` 的 Box Trace 节点接 `Trace Color`（蓝）/ `Trace Hit Color`（红）/ `Draw Time` 调试引脚，命中分支追加 `Draw Debug Sphere` 标出命中点（绿色）；两个组件各自持有 `bShowAttackTraceDebug` 开关（默认关闭，PIE 中临时开启）；已完成，调新招式时随开随用                                                   | 无                         |
| 5   | ✅ 冲刺斩穿刺效果（已接入） | 冲刺斩穿刺：`ANS_PierceWindow` 放置于冲刺斩蒙太奇的攻击窗口期间；`BPI_Combat.SetPierceWindow(bool)` 开启/关闭玩家胶囊体对 `Enemy` 物体通道的忽略；冲刺斩 Box Trace Multi 保持多目标判定，每个敌人每次冲刺斩只结算一次伤害；`BPI_CharacterBase.GetCapsuleComponent()` 获取胶囊体；墙壁、地面等环境碰撞不受影响；冲刺窗口被打断或攻击结束时自动恢复碰撞；接口数：BPI_CharacterBase 11 → 12，BPI_Combat 12 → 13，合计 141 → 143 | 无                         |

### 二、中期（内容扩展）

| #   | 事项                | 说明                                                                                                       | 依赖               |
| --- | ----------------- | -------------------------------------------------------------------------------------------------------- | ---------------- |
| 6   | ✅ AI 招式扩展（Crush / Slam 已接入，Lunge 待做） | 已落地第 4 招 `Crush` 破防重击（2026.12.13：玩家格挡中选破防招，BTD_TargetGuarding + BT 分支）与第 5 招 `Slam` 环身震地（2026.12.14：360° 绕背惩罚，新增 C++ `UBTDecorator_TargetOffAngle` 侧后方判定 + `UBTT_FocusOnTarget` 显式转身 + `BTS_UpdateAIState` 移除每帧转向 + `BPC_AttackTrace` 全向判定，详见历史与 `docs/16-atk-expand-design.md`）；剩余突进连段（`Lunge` 枚举值已有无数据行） | 每招一套攻击 Montage；`DESIGN-ATK-EXPAND`（设计已完成）/ `ATK-01`（Crush，已完成）/ `ATK-02`（Slam，已完成） |
| 7   | ✅ Idle 巡航系统（已接入） | `BP_PatrolRoute` + `BPI_PatrolRoute`（点/数量）；`BPI_AI` 三个巡航接口（`AI_GetPatrolRoute` / `AI_HandlePatrolIndex` / `AI_ClearPatrolIndex`），`BPC_AI` 维护 `PatrolRoute` / `PatrolIndex` / `PatrolDirection`，黑板 `InterestPoint` / `PatrolIndex`；`BP_EnemyBase.PatrolRoute`（逐实例指定）+ `BPI_EnemyBase.GetPatrolRoute`；`BT_EB_Patrol` + `BTT_UpdatePatrolPoint`（MoveTo + Wait 循环，感知/受击中断，丢失目标续巡）；移动速度分层 `BPI_Motor.SetMoveSpeed`（巡航/追击分速）；接口数 143 → 150（2026.12.8 完成）。⚠️ 原记的「`BTS_UpdateAIState` InterpSpeed 转向」已于 2026.12.14 转向重构移除 | 无；任务包 `CRUISE-01~05` |
| 8   | ✅ 玩家背刺（已接入，2026.12.19） | 设计见 [docs/14-backstab-design.md](docs/14-backstab-design.md)（2026.12.17 定稿，2026.12.19 实施）：沿用 `IA_Execute → TryEnterState(Exec) → GetExecuteTarget → BPI_Combat.DoExecution(TargetActor)`；Combat 初级过滤（敌人 / 存活）+【内部函数】`JudgeExecuteType`（正常倒地处决优先 → 背刺 → `None`）；背刺条件为普通敌人 + `AIState == Idle` + 背后半角 <60° + 水平距离 ≤200cm；`E_ExecutionType`（`None` / `Normal` / `Backstab`）；`DT_Executions.Backstab` 行（`Montage_Stealth_Applier` / `Montage_Stealth_Applyee`）必杀普通敌人、完全静默。**实施落点与设计不同**：`OnGrabDamage()` 落在 `BPI_Execution`（`BPC_Combat` / `BPC_AttackTrace` 双端实现），`BPI_AttackTrace.OnGrabDamage` 移除，`AN_GrabDamage` 统一走 `BPI_Execution.OnGrabDamage`；伤害经目标 `BPI_CharacterBase.GetAttributeComponent` → `BPI_Attribute.ReceiveExecutionDamage(1.0)` 结算；处决 / 死亡物理收尾统一走 `E_DeathType.Execution` + `AN_DeathToRagdoll` + `BPI_CharacterBase.PlayDeadEffect`。接口 150 → **153** | 无（资产由用户在编辑器完成并已跑通）；任务包 `DESIGN-BACKSTAB`（设计已完成）/ `EXEC-02`（阶段 1 完成，阶段 2 已接线） |
| 9   | 特效层剩余类型接入（资产已就绪，待接入） | **资产阻塞已解除（2026.12.19 `FX-00`）**：`/Game/Code/VFX/Execution/NS_ExecutionBurst` + `M_ExecutionBurst`、`/Game/Code/VFX/Sweep/NS_SweepDust` + `M_SweepDust` 已落地（均一次性 `Loop Behavior = Once`、0.8s、局部空间、局部 +X 为传播正方向、不依赖 Socket）。**仍待 `FX-01` 接入**：`DT_Effects` 补 `ExecutionBurst` / `SweepDust` 两行（当前仍 3 行）、`BPC_Effect.EffectTypeToName` 补两条映射（漏了会静默不播）、调用点（处决打击帧 `BPI_Execution.OnGrabDamage` 应用处；敌人 `Sweep` 挥出瞬间）。资产规格见 [docs/01 · 特效资产清单](docs/01-character-base.md) | 接入包 `FX-01`（前置 `FX-00` **已完成**）；不新增接口，接口数保持 153 |
| 10  | 多关卡与关卡流程      | 一关一关模式的先决条件：先设计多个关卡再做关卡切换；之后才谈胜利闭环                                                                       | 关卡设计             |
| 11  | 胜利 / 清场闭环     | `BP_GameState` 统计存活敌人 → 全灭 → 胜利 UI（复用死亡 UI 模式）；等第 10 项落地                                                       | 多关卡              |
| 12  | 武器系统优化        | 拔剑 / 收剑过渡（腰间拔剑入场动画与武器绑定切换）、武器装备与切换系统（多武器管理：拾取/切换/对应 Montage 与判定数据）；与特效层刀光挂点、`BPI_WeaponBase` 扩展联动 | 武器模型 / 拔剑动画 / 多套武器数据；任务包 `DESIGN-WEAPON` |

### 三、长期 / 押后

| #   | 事项        | 说明                                                                                                         | 依赖             |
| --- | --------- | ---------------------------------------------------------------------------------------------------------- | -------------- |
| 13  | Attack 博弈系统   | 敌人攻击时的攻防博弈：假动作 / 变招 / 压制节奏 / 对玩家格挡与闪避的针对性应对（如骗弹反、追击闪避）；属战斗深度大项，需先完成 AI 招式扩展与巡航                                    | AI 招式扩展 + 设计            |
| 14  | 地图探索      | 跨越（Vault，MotionWarping 已有基础）→ 攀爬（Ledge 检测 + IK）→ 摆荡（物理绳索）；需专门关卡支撑                                          | 关卡设计 + 动画/IK   |
| 15  | 代码清理      | `AN_Cancel` 空壳处理（接 `SetCancelWindow` 或删除）、`BPI_Combat.ClearAttackData` 补充、`ST_AttackData.PoiseDdamageRate` 拼写修正 | 无；任务包 `CLEAN-01` |

---

## 6，写蓝图时的三条硬规矩

> 本节是 [规范](#规范) 第 7 条「依赖方向」的深度展开。完整规则清单见规范，这里是分层职责的具体边界。

```
① 状态层（BPC_ActionState）不引用任何其他组件
   它只管 CurrentState、bCanCancel 和转场规则

② 伤害规则全部收在 BPC_Attribute
   无敌、完美格挡、完美闪避、减伤、削轫、破韧都在这一个地方判定

③ 战斗层负责「用什么参数」，动画通知负责「什么时候」
   Combat → SetMotionProfile / 调 ReceiveDamage / 调 PlayHitFeedback
   通知   → Motor.StartMotion / StopMotion（位移窗口和动画帧对齐）
   Motor  → 只执行，不判断该不该动

   位移**不**经过 Combat。ANS_Move 直连 BPI_Motor
```

`BPC_CombatFeedBack` **内部再调** `BPC_CameraDirector.Shake`**，Combat 不直接碰 CameraDirector。**

---

---

[↑ 回到目录](#目录)
