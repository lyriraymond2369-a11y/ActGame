# ActProject 长期项目记忆

## 项目定位
UE 5.8，**蓝图 + C++ 混合**动作战斗（2026.12.13 起启用 C++ 模块），只狼式 1v1，PC / 60fps / 同屏敌人 ≤2。定位是学习项目，不追商业完成度。有 git（ActGame）。

## 硬约束
- **已不再是纯蓝图**：2026.12.13 起 `Source/ActProject` 模块启用，逻辑优先用 C++，蓝图只作资产/配置层。`.uproject` 已含 `Modules` 段。
- 跨组件只走 `BPI_` 接口，Cast 只能到 `BPI_CharacterBase` 或组件自己的 `BPI_`。
- 组件归属：`CharacterBase` = Attribute / CombatFeedBack / Motor；`BP_Player` = Combat / ActionState / BufferInput / CameraDirector / LockOn；`BP_EnemyBase` = AI / AttackTrace。
- 一个状态一个变量；能从返回值算出的不存 bool。

## 已确认的决策
- **帧数据已废弃**，统一用秒计算（`CancelStart`、无敌窗口等），不再补 Startup/Active/Recovery。
- **全部代码位移**（BPC_Motor），不使用 Root Motion。
- 砍掉自研战斗调试可视化，用引擎自带工具（Show > Collision、Draw Debug、GameplayDebugger）。不再写这类功能。
- 令牌系统 `MaxToken = Clamp(存活−1, 1, 2)` 先这样设计，之后改。
- 弹反已实现，形态是「完美格挡只削架势 → 架势归零 → 倒地 → 处决」，不是名字意义上的 Parry 接口。
- `docs/` 基本定稿；标「未决 / 待确认」的条目属于「功能多余的设计」，要改先问。
- UE6 不再含蓝图与 Actor 框架（Verse + Scene Graph），结论：继续在 UE5 做项目，**不为未来做兼容层**。
- **AI 执行边界（规范第 10 条）**：AI 一律不直接编辑 `.uasset` / `.umap` / `.ini` / `.uproject`，蓝图步骤只写「人在编辑器里的操作指引」；C++ 代码可由 AI 直接产出。
- **C++ include 铁律**：模块内头文件用「双引号 + 相对自身目录最短路径」，写 `AI/Xxx.h` 会报 C1083（UBT include 根是 `Source/`）。
- git 提交由用户逐次授权的 Claude 审核会话执行，其余 AI 不碰 git；`push` 始终由用户手动。

## 已知缺口
- 霸体未做（`docs/16` 明确：属独立系统，不混进招式包）；无独立攻击冷却（与 WaitTime 共用）。
- 只有一张自研地图 `Code/Level/L_Start`；多关卡与胜利/清场闭环未做。
- `UBTD_TargetGuarding` C++ 反射桥接版：文档曾称已产出，但 `Source/` 内实际无此文件（仅蓝图版 `Content/Enemy/AI/Decorator/BTD_TargetGuarding.uasset`）；反射方案在接口改名/改签名时会静默恒 false。
- **转向归属（2026.12.14 重构）**：`BTS_UpdateAIState` 不再做每帧 `InterpSpeed` 转向；转向改为攻击分支前置 C++ `UBTT_FocusOnTarget`（正面对敌分支放，360° 的 Slam 分支不放，否则侧后判定失效）。副作用：Chase 途中不再自动转向，待实测。
- 现有 C++ 类共 3 个（`Source/ActProject/AI/`）：`UBTDecorator_DistanceThreshold`、`UBTDecorator_TargetOffAngle`、`UBTT_FocusOnTarget`，均只读不写、无黑板键、无反射。

## 相关项目
`E:/UE_project/My_Cpp_Project` = C++ 练习田，只作参照，不反向影响本项目（详见用户级 MEMORY.md）。
