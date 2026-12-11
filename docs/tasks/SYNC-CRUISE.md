# TASK SYNC-CRUISE：巡航+速度控制文档同步 + git 提交

- 执行者：DeepSeek
- 前置：README 已由 Claude 同步完毕（历史 2026.12.8、计划第 7 项、接口总览 150）
- 接口计数：不变（150）

## 目标

把「敌人巡航系统 + 移动速度控制」同步到 docs 子文档，然后提交推送仓库。

## 一、事实清单（唯一真相，照此写，不要自行发挥）

### 新资产

| 资产 | 路径 |
| --- | --- |
| `BP_PatrolRoute` | `Content/Code/Actors/PatrolRoute/BP_PatrolRoute` |
| `BPI_PatrolRoute` | `Content/Code/Actors/PatrolRoute/BPI_PatrolRoute` |
| `BT_EB_Patrol` | `Content/Enemy/AI/BehaviourTree/SubTree/BT_EB_Patrol` |
| `BTT_UpdatePatrolPoint` | `Content/Enemy/AI/Task/BTT_UpdatePatrolPoint` |

### 接口变化

| 接口 | 函数 | 变化 |
| --- | --- | --- |
| `BPI_PatrolRoute`（新建） | `GetPatrolPoint(Index) → PointComponent, bIsValid`；`GetPatrolPointCount() → Count` | +2 |
| `BPI_AI` | `AI_GetPatrolRoute() → PatrolRoute, bLoop`；`AI_HandlePatrolIndex(NewIndex)`；`AI_ClearPatrolIndex()` | 11 → 14 |
| `BPI_EnemyBase` | `GetPatrolRoute() → PatrolRoute` | 2 → 3 |
| `BPI_Motor` | `SetMoveSpeed(Speed)` | 9 → 10 |

合计 143 → **150**。

### 黑板 / 组件变量

- 黑板新增：`InterestPoint`（Vector）、`PatrolIndex`（Integer）
- `BPC_AI` 变量：`PatrolRoute`、`PatrolIndex`、`PatrolDirection`
- `BP_EnemyBase`：`PatrolRoute`（Instance Editable）

### 行为

- 巡航：`BTT_UpdatePatrolPoint` 调 `AI_GetPatrolRoute` + `AI_HandlePatrolIndex` 刷新 `InterestPoint`；`BT_EB_Patrol` 用 `BTTask_MoveTo` + `BTTask_Wait` 循环；感知/受击中断，目标丢失后从当前 `PatrolIndex` 续巡。
- 速度：`BPI_Motor.SetMoveSpeed` 设 `MaxWalkSpeed`；`BP_EnemyBase` 控制巡航/追击分速；`BTS_UpdateAIState` 用 `InterpSpeed` 平滑转向。

## 二、文档修改清单

1. `docs/01-character-base.md`
   - `BPI_Motor` 接口表补 `SetMoveSpeed(float)`（9 → 10）。
   - `BPI_CharacterBase` 不变。
2. `docs/03-enemy.md`
   - `BPI_AI` 接口表补三个巡航接口（11 → 14）。
   - `BPI_EnemyBase` 接口表补 `GetPatrolRoute`（2 → 3）。
   - 新增「巡航系统」小节：路线资产、黑板键、行为树子树、速度分层。
3. `docs/05-independent-interfaces.md`
   - 新增 `BPI_PatrolRoute` 表（2 个函数）。
4. `docs/12-audit.md`
   - 遗留清单：AN_Cancel 划掉（已实现）、ClearAttackData 注 P2。
5. 全文搜索 `合计 143` / `接口数 143`，凡涉及总数处改为 150（README 已改，勿重复改 README）。

## 三、git 提交

确认所有文档改动完成后：

```text
git add README.md docs/
git commit -m "同步巡航系统与移动速度控制：接口 143→150，新增 BPI_PatrolRoute，AI 巡航三接口，SetMoveSpeed"
git push
```

- 只提交 README 与 docs，不要 `git add -A`（避免把未完成的蓝图资产一起提交）。
- 若用户要求把蓝图资产一起提交，以用户明确指示为准。

## 回报格式

按 `docs/tasks/README.md` 通用格式回报，附 git commit 哈希与 push 结果。
