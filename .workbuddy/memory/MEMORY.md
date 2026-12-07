# ActProject 长期项目记忆

## 项目定位
UE 5.8，**纯蓝图**动作战斗，只狼式 1v1，PC / 60fps / 同屏敌人 ≤2。定位是学习项目，不追商业完成度。有 git（ActGame）。

## 硬约束
- 无 `Source/`，不新增 C++、不改 `.uproject` 模块、不引第三方插件。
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

## 已知缺口
- 霸体未做（下一步）；脱战后不回原位；无独立攻击冷却（与 WaitTime 共用）；无巡逻。
- 无死亡重开闭环；只有一张 `L_Start`。

## 相关项目
`E:/UE_project/My_Cpp_Project` = C++ 练习田，只作参照，不反向影响本项目（详见用户级 MEMORY.md）。
