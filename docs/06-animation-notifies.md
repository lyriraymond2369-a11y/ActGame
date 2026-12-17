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

> 处决与投技的演出同样靠动画通知驱动。敌人作为发起方时通知落在 `BPC_AttackTrace`；玩家作为发起方时经 `BPC_Combat`（当前仅 `AN_GrabLoopStart` 为双路探测；`AN_GrabDamage` 玩家路径为背刺设计定稿，待实施）。

| 通知                 | 类型     | 调用的接口                                                                             | 职责                                          |
| ------------------ | ------ | --------------------------------------------------------------------------------- | ------------------------------------------- |
| `AN_GrabContact`   | Notify | `BPI_AttackTrace.OnGrabContact`                                                    | 投技接触帧（对齐用，**占位**）                            |
| `AN_GrabDamage`    | Notify | **现状**：`BPI_AttackTrace.OnGrabDamage`（敌人投技占位）；**设计定稿（待实施）双路分发**：敌人仍走 `BPI_AttackTrace.OnGrabDamage`，玩家攻方走新增 `BPI_Combat.OnGrabDamage` | 投技 / 处决打击帧伤害结算入口（`bGrabDamageApplied` 防重）；背刺分支由攻方 `Montage_Stealth_Applier` 打击帧触发 `BPC_Combat` 一次性伤害结算，重复通知不得重复扣血；受方不承担伤害通知。见 [14](14-backstab-design.md) |
| `AN_GrabLoopStart` | Notify | **双路探测**：优先 `BPI_AttackTrace.OnGrabLoopStarted`，为空再用 `BPI_Combat.OnGrabLoopStarted` | 处决 / 投技蒙太奇进入 Loop 段：启动演出计时器，到期跳转 `End`        |

**要点：**

```
① AN_GrabLoopStart 是当前唯一「双端探测」的通知
   先 GetAttackTraceComponent，为空再 GetCombatComponent
   → 敌人（有 AttackTrace）与玩家（只有 Combat）都能作为处决发起者

   ⭐ 设计定稿（2026.12.17，待实施）：AN_GrabDamage 也扩为双路分发
      敌人 → BPI_AttackTrace.OnGrabDamage；玩家 → 新增 BPI_Combat.OnGrabDamage
      双路探测 / 分支的具体连线在实施时按编辑器既有模式核对；接口 150 → 151 待实施

② 处决收尾以攻击者蒙太奇结束为权威，攻击者调受害者的 HandleExecutionCompleted
   → 受害者此时若已死亡，直接走死亡动画，不回流 Locomotion

③ 这三个通知属动画通知调用的接口函数，不算事件分发器
```

---

