# AI 开工入口（新对话必读）

> 本文件是给任何新对话 AI 的**第一入口**。开工前按顺序读完，即可获得本项目的代码风格与已有 API，无需人类重复交代。

## 0. 项目状态（首要，先看这里）

- **引擎**：UE 5.8；工程名 `ActProject`。
- **本项目已从纯蓝图转为「蓝图 + C++」混合项目**（2026.12.13 启用 C++ 模块，试点链路已在编辑器中跑通）。
- 后续**逻辑优先用 C++ 实现**（Decorator / Task / Service / 组件逻辑等）；**蓝图只作资产与配置层**（蒙太奇、数据表、枚举、结构体、动画通知、行为树资产）。
- **AI 一律不直接编辑任何 `.uasset`**，也不通过 unreal-mcp 或任何自动化方式写蓝图；涉及蓝图的步骤一律写成「人在编辑器里的操作指引」，由用户手动执行。详见 README 规范第 10 条。
- 接口计数基线：**150**（C++ 试点与 Crush 均未改变接口总数）。玩家背刺设计定稿（2026.12.17）实施时预计新增 `BPI_Combat.OnGrabDamage()` → 151，**当前仍为 150**，见 `docs/14-backstab-design.md`。

## 1. 先读（按顺序）

1. `README.md` 的 **「规范」** 章节 —— 代码风格、分层职责、跨组件调用规则、命名约定；**特别看第 10 条「AI 执行边界：不直接编辑蓝图资产」** 与第 9 条「中间变量」。
2. `README.md` 的 **「0，接口总览」** —— 现有全部 BPI 接口与函数数（当前合计 150）。这是**唯一 API 清单**。
3. `README.md` 的 **「6，写蓝图时的三条硬规矩」** —— 战斗/动画/位移的分层边界。
4. 与本次任务相关的 `docs/` 模块文档（见下方索引）。

## 2. 已有 API 在哪

- **不要猜接口名**。所有跨组件调用必须先查 `README.md` 接口总览，再到对应 `docs/0X` 模块文档确认函数签名。
- 接口定义以编辑器蓝图面板为准；`.uasset` 名称表会残留已删函数的旧名，不能直接 grep 判定。
- 蓝图 `BPI_*` 接口**没有 C++ 反射类**：C++ 里静态调用需先迁 `UINTERFACE` 后用 `Execute_`；过渡期只能用反射桥接（见第 4 节）。

## 3. 代码风格要点（摘自规范，完整见 README）

- 跨组件只走 `BPI_*` 接口，不 Cast 具体组件蓝图；Cast 目标一律是基类接口。
- 函数标注四类：【接口】【接口实现】【内部函数】【事件】，缺一不可。
- 枚举新值只追加末尾；一个状态只用一个变量表达。
- 开始/结束两段式机制由发起方计时收尾，不单独开接口。
- 时间源用 `Get Game Time in Seconds`，不用 DeltaTime 累加（顿帧会压 0）。
- 中间变量命名 `middle + 类型`，先定义后使用，禁止跨异步节点使用。

## 4. C++ 现状与约定（本项目为蓝图 + C++ 混合，必读）

- **模块位置**：`Source/ActProject/`（模块名 `ActProject`，根 `Source/`）；`ActProject.Build.cs` 已含 `Core / CoreUObject / Engine / InputCore / AIModule / GameplayTasks / NavigationSystem`。
- **编译**：
  ```
  "E:\UE\UE_5.8\Engine\Build\BatchFiles\Build.bat" ActProjectEditor Win64 Development -Project="E:\UE_project\ActProject\ActProject.uproject" -WaitMutex
  ```
  或用 VS 编译 Editor target / 编辑器 Live Coding；编译后**重启编辑器**新类才会出现在 BT 菜单。
- **include 铁律**：模块内头文件一律「**双引号 + 相对自身目录的最短路径**」（如 `#include "BTD_TargetGuarding.h"`）。UBT 的 include 根是 `Source/`，若写 `#include "AI/Xxx.h"` 会解析失败并报 **C1083**（已踩过坑）。
- **已有 C++ 类**（`Source/ActProject/AI/`，共 3 个）：
  - `UBTDecorator_DistanceThreshold`（`BTDecorator_DistanceThreshold.h`）：零蓝图接口依赖，读黑板浮点距离键判断 `<= Threshold`，BT 里已可挂载（试点已验证链路）。
  - `UBTDecorator_TargetOffAngle`（`BTD_TargetOffAngle.h`，2026.12.14）：继承 `UBTDecorator_BlackboardBase`，经 `GetAIOwner()` → `GetPawn()` 取自身，自身 Forward 与指向目标方向各取水平分量归一化，夹角 `> AngleThreshold`（默认 60°）判侧后方；自身 / 目标 / 黑板 / 键名无效或向量退化 → `false`。只读不写、无黑板键、无反射。用于 Slam 分支选招。
  - `UBTT_FocusOnTarget`（`BTT_FocusOnTarget.h`，2026.12.14）：继承 `UBTTask_BlackboardBase`，逐帧 `RInterpConstantTo` 把自身旋转对准黑板目标；`RotationSpeedDegPerSec`（默认 360，≤0 单帧吸附）/ `YawTolerance`（默认 5°）/ `MaxDuration`（默认 2s，超时也成功）；同步 `SetControlRotation`。只读黑板、不写状态。取代原 `BTS_UpdateAIState` 每帧转向。
- **转向归属已变（2026.12.14）**：`BTS_UpdateAIState` 不再做每帧 `InterpSpeed` 转向；转向改为攻击分支前置 `UBTT_FocusOnTarget`。**360° 的 Slam 分支不放该任务**，否则侧后判定窗口被转掉。详见 `docs/03` 「转向重构」与 `docs/16` 2.4 节。
- **反射桥接脆弱点**：`BTD_TargetGuarding` 的 C++ 反射版（`UBTD_TargetGuarding`，`FindFunction + ProcessEvent` 调蓝图接口消息）**目前不在 `Source/` 内**——实际落地的是蓝图版 `Content/Enemy/AI/Decorator/BTD_TargetGuarding.uasset`。若日后启用反射版，蓝图接口函数改名 / 改签名会让它**静默恒 false**（表现为「招式永不触发」），改接口时必须同步 C++。终态方案是把最小接口迁 C++ `UINTERFACE`（改用 `Execute_` 静态调用），逐招迁移。`UBTDecorator_TargetOffAngle` 不涉及蓝图接口，无此脆弱点。
- **合规**：C++ 源码 `Source/` 正常入库；`Binaries/`、`Intermediate/`、`*.sln` 已被 `.gitignore` 忽略。

## 5. 模块文档索引（docs/）

| 文件 | 内容 |
| --- | --- |
| `01-character-base.md` | 角色基类：组件、接口、结构体、枚举 |
| `02-player.md` | 玩家：动作状态机、连招、闪避、格挡 |
| `03-enemy.md` | 敌人：AI 状态机、行为树、巡航、感知、选招 |
| `04-weapon.md` | 武器 |
| `05-independent-interfaces.md` | 独立接口 |
| `06-animation-notifies.md` | 动画通知与职责 |
| `07-enemy-hit.md` | 敌人受击状态机 |
| `08-perfect-dodge.md` | 完美闪避与无敌帧 |
| `09-perfect-block.md` | 完美格挡 |
| `10-misc-features.md` | 其他功能（令牌、HUD 等） |
| `11-run-maps.md` | 运行导图 |
| `12-audit.md` | 校对差异清单 / 遗留问题 |
| `14-backstab-design.md` | 玩家背刺处决设计（2026.12.17 定稿，待实施）：判定条件、优先级、演出与伤害、双路通知、接口与资产清单 |
| `16-atk-expand-design.md` | AI 招式扩展设计（Crush / Slam / Lunge）：选招、判定、资产需求、分阶段实施 |

## 6. 任务与分工

- `docs/tasks/README.md` —— 任务包索引、执行规范、回报格式、下单语句模板。
- 任务包文件（`docs/tasks/*.md`）—— 每个含精确资产、接口名、连线步骤、验收、回报格式。
- 执行者分工：DeepSeek 做机械执行，Composer 做结构/设计，Claude 做决策与审核。
- 蓝图相关步骤在任务包里一律写成「人在编辑器里的操作指引」；C++ 代码由 AI 直接产出并给出编译 / 挂载步骤。

## 7. 不要做的事

- 不执行 `git commit` / `git push` —— 提交由「用户逐次授权的 Claude 审核会话」执行：用户明确说「提交」后，Claude 按拟提交清单 commit；`push` 仍由用户手动。其余 AI（DeepSeek / Composer）一律不碰 git。
- **不直接编辑任何 `.uasset` / `.umap` / `.ini` / 工程配置**（蓝图 / 数据表 / 枚举 / 蒙太奇 / 结构体 / 动画通知），不经 unreal-mcp 写蓝图；工程配置（如 `.uproject`）改动须由用户手动完成。
- 不改用户没指定的资产。
- 无法确认的引脚/参数/枚举值，标「需在编辑器核对」，不要猜。

## 8. 完成任务后

- 按任务包回报格式反馈（见 `docs/tasks/README.md`）；蓝图侧改动回报写「待人工执行」或「用户已手动完成」，不得声称「AI 已连线 / 已改蓝图」；C++ 侧写清改动文件 + 编译结果。
- 文档类改动只改 Markdown；需要记录历史/计划时按 `md-history-sync` 技能执行，并同步「历史」表与 `docs/12-audit.md`。
