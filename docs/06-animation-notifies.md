# 玩家侧动画通知与职责

> 本文件是模块文档。项目总导航、规范与历史见 [README.md](../README.md)。

## 7，玩家侧动画通知与职责

| 通知                 | 类型          | 调用的接口                                  | 职责                                        |
| ------------------ | ----------- | -------------------------------------- | ----------------------------------------- |
| `ANS_AttackWindow` | NotifyState | `BPI_Combat.OnAttackWindow(bool)`      | 开合攻击判定窗口，驱动 AttackTrace 的命中检测             |
| `ANS_Move`         | NotifyState | `BPI_Motor.StartMotion` / `StopMotion` | 开合代码位移窗口                                  |
| `ANS_LandCheck`    | NotifyState | 自有逻辑（不经过 Combat）                       | 落地检测                                      |
| `ANS_WeaponTrail`  | NotifyState | `BPI_Effect.SetEffectActive`（持续特效开合） | 开合武器刀光（持续特效）的生成区间；刀光已迁移到特效层 |
| `AN_Cancel`        | Notify      | 目前**未接** `SetCancelWindow`             | 取消窗口时机改由 `ST_AttackData.CancelStart` 数据驱动 |
| `ANS_PierceWindow` | NotifyState | `BPI_Combat.SetPierceWindow(bool)`         | 放置于冲刺斩蒙太奇的攻击窗口期间：开启时玩家胶囊体对 `Enemy` 物体通道设为 `Ignore`，可穿过敌人；冲刺结束后恢复 `Block` |

**三个要点：**

```
① 通知统一走 BPI_CharacterBase → GetMotorComponent / GetCombatComponent
   Cast 目标是基类接口，不 Cast To BPI_Player
   → 敌人挂同一套通知也不用改

② 位移窗口由通知控制，不是「整个蒙太奇都在动」
   → 前摇不会提前滑出去，位移只发生在配了 ANS_Move 的那一段

③ AN_Cancel 目前是空壳
   取消窗口由 Combat 按 CancelStart 自己开合
   要么删掉这个通知，要么改成让它调 SetCancelWindow —— 别两边都做

④ ANS_WeaponTrail 改走特效层，不再直接操作武器
⑤ ANS_PierceWindow 调用 `BPI_Combat.SetPierceWindow`，用于冲刺斩穿刺窗口期间胶囊体对 `Enemy` 通道的 Ignore / Block 切换
   开合刀光改为 BPI_Effect.SetEffectActive（持续特效）
   武器只提供挂接点（Socket），换刀、双持都不用改通知
```

---

## 7-1，敌人侧动画通知与职责

> 敌人与玩家共用动画通知链路，但**预警与倒地演出是敌人专属通知**：玩家攻击 Montage 不放预警通知，避免玩家自身触发红光。

| 通知                          | 类型          | 调用的接口                                   | 职责                                                       |
| --------------------------- | ----------- | --------------------------------------- | -------------------------------------------------------- |
| `ANS_AttackWarning`         | NotifyState | `BPI_CombatFeedBack.SetAttackWarning(bool)` | 覆盖攻击前摇段：Begin 开启全身红光 + `Custom Depth` 描边 + 预警音，End 全部关闭 |
| `ANS_Enemy_AttackWindow`    | NotifyState | `BPI_AttackTrace.OnAttackWindow(bool)`  | 敌人攻击判定窗口开合（与玩家 `ANS_AttackWindow` 同一职责位，按敌人 Montage 配置） |
| `ANS_Telegraph`             | NotifyState | 依具体实现（预警段计时/表现开关）                        | 攻击预警段的区间标记，用于驱动预警表现时长（与 `ANS_AttackWarning` 配合或替代） |
| `AN_Enemy_KnockDownLoopStart` | Notify    | `BPI_AttackTrace.OnKnockDownLoopStarted` | 敌人倒地 Montage 进入 Loop：启动倒地计时器，到期跳转 `End`                     |

**要点：**

```
① ANS_AttackWarning 只放在敌人攻击 Montage，玩家攻击 Montage 不放
   → 否则玩家攻击时自身也会发红光

② 预警通知的位置由动画师决定：起点在前摇 25%~35% 处，终点与攻击窗口开启帧对齐
   → 红光灭 = 判定即将生效，是给玩家的"该防了"信号

③ AN_Enemy_KnockDownLoopStart 只发通知，不做 SetTimer / JumpToSection
   → Timer 与跳段全部由 BPC_AttackTrace 内部处理

④ 敌人播完倒地后保持受控，不回流 Chase/Idle（死亡优先）
```

---

## 7-2，处决 / 投技通知

> 处决与投技的演出同样靠动画通知驱动。**2026.12.19 起 `AN_GrabDamage` 与 `AN_GrabLoopStart` 一样走双路探测**，最终 Cast 目标统一为接口，不再按 Owner 分叉到两个不同接口。

| 通知                 | 类型     | 调用的接口                                                                             | 职责                                          |
| ------------------ | ------ | --------------------------------------------------------------------------------- | ------------------------------------------- |
| `AN_GrabContact`   | Notify | `BPI_AttackTrace.OnGrabContact`                                                    | 投技接触帧（对齐用，**占位**）                            |
| `AN_GrabDamage`    | Notify | **统一 `BPI_Execution.OnGrabDamage()`**（`BPC_Combat` / `BPC_AttackTrace` 双端实现；原 `BPI_AttackTrace.OnGrabDamage` 已移除） | 投技 / 处决打击帧伤害结算入口。沿用 `AN_GrabLoopStart` 的既有双路探测：先 `GetAttackTraceComponent`、为空再 `GetCombatComponent`，Cast 目标为接口 `BPI_Execution`。玩家侧 `BPC_Combat` 只对本次有效的处决 / 背刺演出实例响应（判型 `Backstab`、目标有效且存活、单次结算守卫防重），经目标 `BPI_CharacterBase.GetAttributeComponent` → `BPI_Attribute.ReceiveExecutionDamage(1.0)` 结算，**通知内不重复播死亡 / RagDoll / 溶解**；受方不承担伤害通知。见 [14](14-backstab-design.md) |
| `AN_GrabLoopStart` | Notify | **双路探测**：优先 `BPI_AttackTrace.OnGrabLoopStarted`，为空再用 `BPI_Combat.OnGrabLoopStarted` | 处决 / 投技蒙太奇进入 Loop 段：启动演出计时器，到期跳转 `End`        |

**要点：**

```
① 双路探测（先 GetAttackTraceComponent，为空再 GetCombatComponent）
   → 敌人（有 AttackTrace）与玩家（只有 Combat）都能作为处决发起者
   ⭐ 2026.12.19：AN_GrabDamage 也改成同一套双路探测，
      但最终 Cast 目标是接口 BPI_Execution（双端实现），
      不再按 Owner 的 BPI_EnemyBase / BPI_Player 分叉到两个接口

② 处决收尾以攻击者蒙太奇结束为权威，攻击者调受害者的 HandleExecutionCompleted
   → 受害者此时若已死亡，只清处决记录，不得重播死亡蒙太奇、不得重复溶解

③ 这三个通知属动画通知调用的接口函数，不算事件分发器
```

---

## 7-3，死亡 / 处决物理收尾通知（2026.12.19 统一）

> 普通死亡与处决死亡共用同一条收尾链，**不再新增专用通知**。

| 通知                 | 类型     | 调用的接口                                        | 职责                                          |
| ------------------ | ------ | -------------------------------------------- | ------------------------------------------- |
| `AN_DeathToRagdoll` | Notify | `BPI_CharacterBase.IsCharacterDead()` 守卫 → `BPI_CharacterBase.StartRagdoll()`；收尾统一走 `BPI_CharacterBase.PlayDeadEffect` | **两端通用通知**（`Code/AnimNotify/`）：死亡蒙太奇与处决受方蒙太奇共用，具体蒙太奇以编辑器为准。`PlayDeadEffect` 守卫 `IsDead`（非致死的投技 / 普通演出空跑），播放死亡特效并按定时销毁角色蓝图（玩家与敌人两端相同） |

**要点：**

```
① 处决死亡类型用 E_DeathType.Execution，其死亡动画绑定置空，不参与正常死亡动画分派
   → None 仍只表示「无 / 未设置」，不再被处决借用
② 收尾链：AN_DeathToRagdoll → StartRagdoll → PlayDeadEffect（死亡特效 + 定时销毁）
③ 旧文档里的 AN_Enemy_DeathToRagdoll 在工程内不存在，实际资产是 Code/AnimNotify/AN_DeathToRagdoll
④ 玩家同样按定时销毁（不再保留尸体）；死亡 UI 与销毁时机以编辑器为准
```

---

