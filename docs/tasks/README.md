# 任务包索引（Task Packs）

> 本目录把已敲定的设计方案固化为可执行任务包。用户只需把「关键词」交给对应 AI 模型执行。
> 执行者约定：**DeepSeek = 机械执行（连线/填表/同步文档）**，**Composer = 涉及全局结构/设计判断的改动**。
> 所有 AI 遵循：只改指定文件对应的资产；不执行 git commit / push；完成后按包内「回报格式」反馈。

## 关键词表

| 关键词 | 文件 | 执行者 | 前置 | 状态 |
| --- | --- | --- | --- | --- |
| `CRUISE-01` | CRUISE-01-patrol-route.md | DeepSeek | 无 | **已完成** |
| `CRUISE-02` | CRUISE-02-enemy-route-bind.md | DeepSeek | CRUISE-01 | **已完成** |
| `CRUISE-03` | CRUISE-03-ai-patrol-interfaces.md | DeepSeek | CRUISE-01、CRUISE-02 | **已完成** |
| `CRUISE-04` | CRUISE-04-move-speed.md | DeepSeek | 无（可与 01~03 并行） | **已完成** |
| `CRUISE-05` | CRUISE-05-bt-patrol-subtree.md | Composer | CRUISE-01~04 全部完成 | **已完成** |
| `FX-00` | FX-00-niagara-assets.md | 用户手动（UE 编辑器 / 美术）+ Claude 出规格 | 无 | **已完成（2026.12.19）**：4 个资产落地（`NS_ExecutionBurst` / `M_ExecutionBurst` / `NS_SweepDust` / `M_SweepDust`）；遗留 5 条动态边界 Warning |
| `FX-01` | FX-01-remaining-effects.md | DeepSeek | `FX-00` **已完成**（两套 Niagara 资产就绪） | 待执行（**阻塞已解除，2026.12.19**）：`DT_Effects` 补 2 行 + `EffectTypeToName` 映射 + 调用点 |
| `CLEAN-01` | CLEAN-01-code-cleanup.md | DeepSeek | 无 | **已关闭（拆分）** |
| `EXEC-01` | EXEC-01-enemy-execute-check.md | DeepSeek | 需编辑器在线 | **已完成** |
| `EXEC-02` | EXEC-02-execution-completion.md | Composer + 用户编辑器操作 | `DESIGN-BACKSTAB` 已定稿；需编辑器审计 | **阶段 1 / 2 已由用户在编辑器实施并跑通（2026.12.19）**；剩余待核对项见 `docs/12` ⑲ |
| `RENAME-01` | RENAME-01-poisedamage.md | 用户手动 + DeepSeek 同步文档 | 需先备份 | 待执行 |
| `SYNC-CRUISE` | SYNC-CRUISE.md | DeepSeek | README 已由 Claude 改完 | 待执行 |
| `ATK-01` | ATK-01-crush-implement.md | DeepSeek | 需编辑器在线 | **已完成** |
| `ATK-02` | ATK-02-slam-implement.md | DeepSeek | ATK-01 已完成；需编辑器在线 | **已完成** |
| `SYNC-ATK-01` | SYNC-ATK-01.md | DeepSeek | README 历史行已由 Claude 补 | **已完成** |
| `SYNC-EXEC-02` | SYNC-EXEC-02.md | DeepSeek（仅改 Markdown） | README 历史行 `2026.12.19` 已由 Claude 写入；接口面板已核实（合计 153） | **已完成（2026.12.19）**；剩余节点级核对项见包内 §3 |
| `DESIGN-BACKSTAB` | DESIGN-BACKSTAB.md | Composer | 无 | **设计已完成（2026.12.17 定稿，见 `docs/14-backstab-design.md`）；已实施（2026.12.19）** |
| `DESIGN-WEAPON` | DESIGN-WEAPON.md | Composer | 无 | 待执行 |
| `DESIGN-ATK-EXPAND` | DESIGN-ATK-EXPAND.md | Composer | 无 | **已完成（设计；Crush / Slam 均已落地，Lunge 待做）** |

## 通用执行规范（每个 AI 都必须遵守）

1. 只改任务包列出的资产 / 文件，不顺手「优化」别处。
2. 不执行 `git commit` / `git push` —— 提交由「用户逐次授权的 Claude 审核会话」执行：用户明确说「提交」后，Claude 按拟提交清单 commit；`push` 仍由用户手动。DeepSeek / Composer 一律不碰 git。
3. 蓝图接口 / 函数一律按包内给出的**精确名称**创建，不得自行改名。
4. 无法确认的资产内容（引脚名、参数名、枚举值）标记「需在编辑器核对」，不要猜。
5. 接口数量必须与包内「接口计数」一致；若发现现状不一致，停止执行并回报差异。
6. AI 不通过 unreal-mcp 或任何自动化方式直接编辑 .uasset（蓝图 / 数据表 / 枚举 / 蒙太奇 / 结构体 / 动画通知等）。
   涉及蓝图的步骤在任务包里写成「人在编辑器里的操作指引」，由用户手动执行；
   AI 只负责文档、设计、C++（若项目启用）与回报审核，不声称「已连线 / 已修改蓝图」。
7. 完成后按格式回报：

```text
完成：<关键词>
改动资产：<列表>
接口数变化：<旧> → <新>
未完成/偏差：<逐条列出，没有写「无」>
PIE 验证结果：<按包内验收清单逐条勾选>
```

## 接口计数基线（2026.12.8，巡航+速度控制完成后）

```text
合计 150 个接口函数
BPI_AI 14 / BPI_CharacterBase 12 / BPI_Combat 13 / BPI_CombatFeedBack 13 /
BPI_Motor 10 / BPI_EnemyBase 3 / BPI_PatrolRoute 2 / BPI_Effect 3 / BPI_AttackTrace 9 ...
```

> **2026.12.17 注**：玩家背刺设计定稿拟新增【接口】`BPI_Combat.OnGrabDamage()`，**实施后** `BPI_Combat` 13 → 14、合计 151；设计阶段接口数仍为 **150**（见 `docs/14-backstab-design.md`）。
>
> **2026.12.19 注（实际实施，与设计不同）**：`OnGrabDamage()` 落在 `BPI_Execution`（`BPC_Combat` / `BPC_AttackTrace` 双端实现），`BPI_AttackTrace.OnGrabDamage()` 移除；`BPI_CharacterBase` 同时新增 `GetEffectComponent` / `PlayDeadEffect` / `StartRagdoll`。当前基线：`BPI_Execution` 5 / `BPI_AttackTrace` 8 / `BPI_CharacterBase` 15 / `BPI_Combat` 13，合计 **153**（已按编辑器面板核实）。

巡航链路已完成：合计 **150**（CRUISE-01 +2：BPI_PatrolRoute；CRUISE-02 +1：BPI_EnemyBase.GetPatrolRoute；CRUISE-03 +3：BPI_AI 三接口；CRUISE-04 +1：BPI_Motor.SetMoveSpeed）。

## 下单语句模板

用户派发任务时使用以下语句（每次只派一个包）：

**派给 DeepSeek（执行）**
   执行任务包：docs/tasks/<KEY>.md
   规范：docs/tasks/README.md
   要求：<特殊约束，如先核对再动手 / 缺资产即停止>
   完成后按 README 回报格式回复；不要 git commit / push。

**派给 Composer（设计/结构）**
   执行任务包：docs/tasks/<KEY>.md
   规范：docs/tasks/README.md
   要求：<只出设计文档 / 指定要读的资产范围 / 不要改范围外内容>
   完成后回报：设计包→文档路径+需拍板选项清单；执行包→按 README 回报格式。

**回传 Claude（审核/决策）**
   <KEY> 回报如下：<贴原回报>。请审核、指出偏差，并给出下一包的下单语句。
