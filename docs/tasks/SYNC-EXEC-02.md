# TASK SYNC-EXEC-02：处决伤害接入与处决 / 死亡物理收尾的文档同步

- 执行者：DeepSeek（仅改 Markdown）／历史行与审核由 Claude 负责
- 任务状态：**已完成（2026.12.19）**——本文件留档同步结果与剩余核对项
- 硬约束：不改 `.uasset` / `.umap` / `.ini` / 工程配置；不执行 `git commit` / `git push`；接口计数以编辑器「我的蓝图 → 函数」面板为准；不再改 README「历史」行（已定稿）

## 1. 核实基线（编辑器面板，2026.12.19）

```text
BPI_Execution       4 → 5   新增 OnGrabDamage()（BPC_Combat / BPC_AttackTrace 双端实现）
BPI_AttackTrace     9 → 8   移除 OnGrabDamage()
BPI_CharacterBase  12 → 15  新增 GetEffectComponent() / PlayDeadEffect() / StartRagdoll()
BPI_Combat         13 → 13  不变（OnGrabDamage 未落在 BPI_Combat）
合计               150 → 153
```

> 2026.12.17 设计稿曾计划把 `OnGrabDamage` 加在 `BPI_Combat`（150 → 151），**实际落点是 `BPI_Execution`**；写代码与查接口一律以 README「0，接口总览」（合计 153）为准。

## 2. 已同步的文档（结果留档）

| 文件 | 关键改动 | 状态 |
| --- | --- | --- |
| `README.md` | 历史行 `2026.12.19`（`BPI_Execution` +`OnGrabDamage`、`BPI_AttackTrace` −`OnGrabDamage`、`AN_GrabDamage` 统一走 `BPI_Execution`、处决死亡 `E_DeathType.Execution` + 空死亡动画、`AN_DeathToRagdoll` 单链 → `StartRagdoll` / `PlayDeadEffect`、接口 150 → 153）；接口总览 153 + 变更说明；计划 #8 ✅ 已接入 | ✔ |
| `docs/00-ai-onboarding.md` | 接口基线 153、`OnGrabDamage` 落点提醒 | ✔ |
| `docs/01-character-base.md` | `BPI_CharacterBase` 15 个函数（含 `GetEffectComponent` / `StartRagdoll` / `PlayDeadEffect`）；`E_DeathType.Execution` 规则；死亡 / 处决物理收尾链（玩家与敌人同样定时销毁、不保留尸体） | ✔ |
| `docs/02-player.md` | `BPI_Execution` 5 个函数；`OnGrabDamage` 玩家侧实现口径；玩家处决致死收尾 | ✔ |
| `docs/03-enemy.md` | `BPI_AttackTrace` 8 个函数（`OnGrabDamage` 已移除）；`PlayEnemyDeath` 处决死亡空动画；敌人死亡链 | ✔ |
| `docs/06-animation-notifies.md` | `AN_GrabDamage` 统一入口；新增 `AN_DeathToRagdoll` 行与收尾链要点 | ✔ |
| `docs/12-audit.md` | 顶部合计 153；⑲ 差异条（落点变化、收尾收敛、`None` 不再承载处决死亡）；⑬ 死亡流程闭环 | ✔ |
| `docs/14-backstab-design.md` | 状态改「已实施（2026.12.19）」；实施结果与两处落点差异；接口 150 → 153 | ✔ |
| `docs/tasks/README.md` | `EXEC-02` / `DESIGN-BACKSTAB` 状态；2026.12.19 基线注 | ✔ |
| `docs/tasks/EXEC-02-execution-completion.md` | 阶段 1 / 2 已落地口径 | ✔ |

## 3. 剩余核对项（节点级，需在编辑器确认；核对后按「先写 `docs/12` 差异条，再改其他文档」流程处理）

```text
□ PlayDeadEffect / StartRagdoll 的精确签名与内部节点顺序
   （停蒙太奇、停 BPC_Motor 位移、关胶囊碰撞 / Movement、Mesh 切物理 Profile、
     死亡特效种类与时长、销毁延时；玩家分支是否与敌人完全一致）
□ 玩家死亡 UI 弹出与 PlayDeadEffect 定时销毁的先后、销毁时长
□ BTT_PlayEnemyDeath / BPC_AI / BT_EnemyBase 的死亡分支节点级改动
   （`DeathType == Execution` 是否已显式早退、是否还有每帧轮询触发死亡表现）
□ DT_EnemyReactions.Death_Execution / DT_Reactions.Death_Execution 行的 Montage 是否确为空
□ AN_DeathToRagdoll 实际放置的蒙太奇清单（死亡行 / 处决受方行 / 其它）
□ E_DeathType 实际值序列（`Execution` 是否仍在末尾）
□ AN_GrabDamage 双路探测节点与放置蒙太奇；BPC_Combat.OnGrabDamage 守卫与结算点
```

## 4. 完成项（不再重复做）

```text
✔ 全文不再出现 BPI_Combat.OnGrabDamage / BPI_AttackTrace.OnGrabDamage（除历史与差异留档）
✔ 全文统一 AN_DeathToRagdoll（旧名 AN_Enemy_DeathToRagdoll 已标注为不存在）
✔ 全文统一 E_DeathType.Execution，None 只作空值保护
✔ 无 docs/17（该草案已废弃，最终方案为 AN_DeathToRagdoll 单链）
✔ 接口计数五处一致：README 总览 / docs/00 / docs/12 顶部 / docs/14 / docs/tasks = 153
```

## 5. 回报格式（用于后续核对轮次）

```text
核对轮次：SYNC-EXEC-02 §3
核对结果：逐项（面板 / 编辑器实际值）
与文档不符处：逐条（已写入 docs/12 ⑲）
仍待核对：逐条
```
