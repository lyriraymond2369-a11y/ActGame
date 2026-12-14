# TASK ATK-02：Slam（环身震地）实施

> **✅ 已完成（2026.12.14）** —— 本包为实施记录，**任务包内的示例代码与实际入库代码不一致，以 `Source/` 为准**：
> - 装饰器实际类名 `UBTDecorator_TargetOffAngle`（非 `UBTD_TargetOffAngle`），文件 `Source/ActProject/AI/BTD_TargetOffAngle.h`
> - 基类实际为 `UBTDecorator_BlackboardBase` + `GetSelectedBlackboardKey()`（非 `UBTDecorator` + 手写 `TargetActorKey`）
> - 自身获取实际为 `GetAIOwner()` → `GetPawn()`（非 `OwnerComp.GetOwner()`），已按 `docs/16` 第 0 节纠偏要求实现
> - 判定实际用角度 `> AngleThreshold`（默认 60°），非点积 `dot < OffAngleThreshold`
> - 蒙太奇实际名 `Montage_E_G_Slam`（`Content/Enemy/Animation/Montage/Slam/`），非 `Montage_Enemy_Slam`
> - **包外新增**：转向重构 —— `BTS_UpdateAIState` 移除每帧 `InterpSpeed` 转向，新增 C++ `UBTT_FocusOnTarget`
>   （`Source/ActProject/AI/BTT_FocusOnTarget.h`）；正面对敌分支前置该任务，**Slam 分支不放**。
>   原因：原 BTS 每帧转向会在进攻击前强制面向目标，使侧后判定永远为 false、Slam 永不触发。
> - 接口数：150 → 150（无变化）
>
> 落地细节见 `docs/03`「攻击选招」「转向重构」、`docs/16` 第 0 / 2.4 / 7 节、`docs/12` ⑰。

- 执行者：DeepSeek（按本文逐条连线）+ Claude 复核
- 前置：ATK-01（Crush）已完成并推送；**需 UE 编辑器运行 + unreal-mcp 在线**
- 接口计数：不变（150）——本任务不新增任何接口、不改分发器
- 设计依据：`docs/16-atk-expand-design.md` 第 1.2 节与第 2 节

## 目标

在现有 Crush 基础上新增第 5 招 `Slam`（环身震地）：玩家**贴身绕背 / 乱滚穿身**时，敌人优先选此招；360° 环身判定打穿「背后安全区」，强制玩家穿越后必须拉开距离，而非贴背站桩输出。

## 已核实的现状（可直接使用）

- 选招架构：`BTS_UpdateAIState` 只发 `AI_SetState(Attack)`；具体招式选择在 `BT_EnemyBase` Selector 分支 + `BTT_EnemyAttack`（Common 族传空 RowName 时随机；`AttackByType(E_AttackType, FName)` 按行名播放）。
- Crush 已落地：`E_AttackType` 已有 `Crush`（末尾）；`BT_EnemyBase` Selector 已有 Crush 分支（在 Sweep 之前）；`BTD_TargetGuarding` 已存在（`Enemy/AI/Decorator/`，蓝图或 C++，视你执行 ATK-01 时的实现而定）。
- 攻击执行层 `BPC_AttackTrace` 无需改动：`ANS_Enemy_AttackWindow → OnAttackWindow` 开关窗口、蒙太奇 `On Completed` 还令牌 + `AI_ReturnToInitialState` 均为通用机制。
- 命中分流已有：`ReceiveDamage` 返回 `Blocked` → BlockSpark，普通伤害 → HitSpark，无需新代码。
- `ST_AttackData` 已有 `PoiseDdamageRate`、`HitStop`、`LaunchEnemy` 等字段，够用，**不改结构体**。

## 操作清单

### A. 蒙太奇通知（编辑器内）

打开 `Content/Enemy/Animation/Montage/Sweep/` 旁新建 `Montage_Enemy_Slam`，确认/补齐：

| 项 | 要求 |
| --- | --- |
| Slot | 照抄 `Montage_E_G_Common_1` 的 Slot 与 Blend 设置 |
| `ANS_AttackWarning` | 前摇开始时放置，持续到**攻击判定帧之前**结束；总预警时长 ≥0.5s |
| `ANS_Enemy_AttackWindow` | 在转身下砸命中帧 Begin，约 0.15~0.2s 后 End（窗口=判定帧） |
| 段/Section | 单段，不需要 SectionStart；`Next` 留空 |

> Slam 是 360° 招式，**必须有可读预警信号**；Warning 覆盖前摇 25%~100%，最好再配合地面环形预警特效（表现层，FX-01 范围，功能验收可先不依赖）。

### B. 枚举（`Code/Enum/E_AttackType`）

追加末尾：`Slam`（现顺序 Common → Sweep → Lunge → Crush → **Slam**）。禁止插中间。

### C. `DT_EnemyAttacks` 新增行 `Slam`

| 列 | 值 | 说明 |
| --- | --- | --- |
| ID | `Slam` | 与行名一致 |
| AttackType | `Slam` | |
| Montage | `Montage_Enemy_Slam` | |
| Next / SectionStart | 空 / 空 | |
| CancelStart | 0 | 敌人不走取消窗口 |
| DamageRate | 0.9（0.8~1.0） | 穿身惩罚应疼，低于必杀级 |
| PoiseDdamageRate | 1.2（1.0~1.3） | 主打「不能贴身站着」，不主打破韧 |
| HitStop | 0.08（0.07~0.09） | |
| LaunchEnemy | 全向外推（200 量级） | 命中即把玩家推出 250 环，强制距离重置 |
| LaunchSelf / MotionSelf | 0 / 0 | |
| MoveSpeed | 默认 600 | ＜610 无代码位移 → 原地 |
| 其余 | 默认 | 照抄 Crush 行 |

### D. 新建装饰器 `BTD_TargetOffAngle`（只读查询，不写任何状态）

建议延续 C++ 试点基础，在 `Source/ActProject/AI/` 新建：

`BTD_TargetOffAngle.h`

```cpp
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTDecorator.h"
#include "BTD_TargetOffAngle.generated.h"

/**
 * 目标是否处于自身侧后方（C++ 版，过渡方案：蓝图接口反射桥接）。
 * 逻辑：dot(自身 Forward, 指向目标的 2D 方向) < OffAngleThreshold
 * 注意：BPI_Player 为纯蓝图接口，这里只读黑板 TargetActor + 计算点积，
 *       不涉及蓝图接口调用，无反射脆弱点。
 */
UCLASS()
class ACTPROJECT_API UBTD_TargetOffAngle : public UBTDecorator
{
	GENERATED_BODY()

public:
	UBTD_TargetOffAngle();

	/** 黑板中目标 Actor 的键名（只读，不写）。 */
	UPROPERTY(EditAnywhere, Category = "Condition")
	FName TargetActorKey = TEXT("TargetActor");

	/** 点积阈值。dot < 该值 判定为侧后方（约 0.5 表示 >60°）。 */
	UPROPERTY(EditAnywhere, Category = "Condition", meta = (ClampMin = "-1", ClampMax = "1"))
	float OffAngleThreshold = 0.5f;

protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;

private:
	AActor* GetTargetActor(const UBehaviorTreeComponent& OwnerComp) const;
};
```

`BTD_TargetOffAngle.cpp`

```cpp
#include "BTD_TargetOffAngle.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"

UBTD_TargetOffAngle::UBTD_TargetOffAngle()
{
	NodeName = TEXT("Target Off Angle");

	bNotifyBecomeRelevant = false;
	bNotifyCeaseRelevant = false;
}

AActor* UBTD_TargetOffAngle::GetTargetActor(const UBehaviorTreeComponent& OwnerComp) const
{
	const UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (BlackboardComp == nullptr)
	{
		return nullptr;
	}
	return Cast<AActor>(BlackboardComp->GetValueAsObject(TargetActorKey));
}

bool UBTD_TargetOffAngle::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AActor* Target = GetTargetActor(OwnerComp);
	if (Target == nullptr)
	{
		return false;
	}

	const ACharacter* Self = Cast<ACharacter>(OwnerComp.GetOwner());
	if (Self == nullptr)
	{
		return false;
	}

	const FVector SelfLoc = Self->GetActorLocation();
	const FVector TargetLoc = Target->GetActorLocation();

	const FVector2D SelfForward2D(Self->GetActorForwardVector().X, Self->GetActorForwardVector().Y);
	const FVector2D ToTarget2D((TargetLoc - SelfLoc).X, (TargetLoc - SelfLoc).Y);

	if (!ToTarget2D.IsNearlyZero())
	{
		ToTarget2D.Normalize();
	}

	const float Dot = FVector2D::DotProduct(SelfForward2D, ToTarget2D);
	return Dot < OffAngleThreshold;
}

FString UBTD_TargetOffAngle::GetStaticDescription() const
{
	return FString::Printf(TEXT("%s: dot < %.2f"), *Super::GetStaticDescription(), OffAngleThreshold);
}
```

编译后，BT 编辑器里右键分支 → Add Decorator → 应出现 **「Target Off Angle」**。

### E. `BT_EnemyBase` Selector 新增 Slam 分支（依赖 D 完成）

分支顺序（攻击段，Crush 分支**之后**、Sweep 分支**之前**）：

```
… 受控/死亡分支（不动）
Crush 分支（不动）
【新增】Slam 分支
    BTD：[D] BTD_TargetOffAngle（自定义，见上）
    BTD：Distance ≤ 250（照抄 Sweep 分支的距离条件写法，只改阈值）
    BTD：Cooldown 8s（BT 内建 Cooldown 装饰器）
    └─ BTT_EnemyAttack(RowName = "Slam")
Sweep 分支（≤125，不动）
Common 分支（125~350，不动）
```

要点：

- Slam 分支必须排在 Sweep/Common **之前**（绕背时 Sweep 的正面判定本来也打不到，先给 Slam 机会）。
- BTT_EnemyAttack 传**确切行名** `Slam`（不传空——空 RowName 是 Common 族随机口径）。
- 令牌 / Attack CD / Exec 闸门全部复用 BTS 既有逻辑，不在 BT 里重复；**BTS 保持零改动**。

### F. 360° 判定实现（拍板选项 3A）

`BPC_AttackTrace` 加 Slam 分支：

- 命中中心 = 敌人自身位置（偏移=0）；
- 判定体 = 全向 Box Trace 或 Sphere Trace，Extent/半径 ≥250；
- 只在 Slam 行生效，不影响 Crush/Sweep/Common；
- 同一次攻击多个重叠命中只结算一次伤害（复用既有防重逻辑）。

> 不采用「双段正面判定拼环身」的兜底方案（双段结算风险高）。

## 红线汇总

```
✗ 不新增接口 / 不改分发器 / 接口数保持 150
✗ 不动 BPC_AttackTrace 以外的执行组件、不动 BTS_UpdateAIState
✗ 不改 ST_AttackData 结构体、不改玩家资产
✗ 枚举只追加末尾
✗ 不在组件里 SetTimer 做招式冷却（用 BT Cooldown 装饰器）
✗ 新资产仅：DT_EnemyAttacks 一行、E_AttackType 末尾值、Montage_Enemy_Slam、BTD_TargetOffAngle（C++ 或蓝图）、BT 分支
```

## 实施顺序

```
① Montage_Enemy_Slam 通知（编辑器）
② E_AttackType 追加 Slam（末尾）
③ DT_EnemyAttacks 新增 Slam 行
④ 新建 BTD_TargetOffAngle（C++ 代码见 D，或蓝图等价实现）
⑤ BT_EnemyBase Selector 插入 Slam 分支（Crush 之后、Sweep 之前）
⑥ 按选项 3A 在 BPC_AttackTrace 加 Slam 360° 判定
```

## 验收标准（PIE，开 bShowAttackTraceDebug）

| # | 场景 | 预期 |
| --- | --- | --- |
| 1 | 玩家从正面贴近并闪避穿过敌人站到背后（距离 ≤250） | 冷却好后出 Slam；调试框显示**全向覆盖**，背后命中结算一次伤害（不重复结算） |
| 2 | 玩家站正面 ≤250 不绕背 | **永不**出 Slam；Sweep/Common 行为与现状完全一致 |
| 3 | 玩家穿身后立刻拉开 >250 | Slam 仍会放出（前摇已启动）但判定落空 → 证明「拉开距离」是有效应对 |
| 4 | 玩家在预警内完美格挡 Slam | 免伤 + 清格挡 CD + 反击窗口照旧，不破韧 |
| 5 | 玩家 Exec 中 | 仍不出任何招（EXEC-01 不回归） |
| 6 | 令牌名额已满 | 不进 Attack，无异常 |
| 7 | 冷却 | 8s 内不重复出 Slam |
| 8 | Slam 全流程结束 | 先还令牌再回 Chase/Idle，无残留状态 |
| 9 | Crush 仍正常 | 引入 Slam 后不影响 Crush（回归） |

## 回报格式

按 `docs/tasks/README.md` 通用格式回报：

```text
完成：ATK-02
改动资产：<列表，含 C++ 源码与 .uasset>
接口数变化：150 → 150
未完成/偏差：<逐条列出，没有写「无」>
PIE 验证结果：按本包验收清单逐条勾选
```
