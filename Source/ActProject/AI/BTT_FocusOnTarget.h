#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTT_FocusOnTarget.generated.h"

/**
 * 行为树任务：把自身朝向对准黑板目标（通常是 TargetActor）。
 *
 * 设计意图：取代原先放在 BTS_UpdateAIState 里的每帧 InterpSpeed 转向，
 * 让「转身对准」成为 BT 里可显式摆放的一步。
 * → 需要正面对敌的招式（Crush / Sweep / Common）在攻击前先跑本任务；
 * → 360° 的 Slam 不放本任务，保留「玩家已绕到侧后方」的判定窗口。
 *
 * 逐帧按 RotationSpeedDegPerSec 旋转；进入 YawTolerance 或超过 MaxDuration 后返回成功。
 * 只读黑板，不写黑板、不写 AI 状态。
 */
struct FBTFocusOnTargetMemory
{
	/** 已消耗时长（秒），用于 MaxDuration 兜底。 */
	float ElapsedTime = 0.f;
};

UCLASS()
class ACTPROJECT_API UBTT_FocusOnTarget : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTT_FocusOnTarget();

	/** 转向角速度（度/秒）。<= 0 表示立即对准（单帧吸附）。 */
	UPROPERTY(EditAnywhere, Category = "Focus")
	float RotationSpeedDegPerSec = 360.f;

	/** 对准容差（度）。进入该角度内即判定完成，避免为最后零点几度空转。 */
	UPROPERTY(EditAnywhere, Category = "Focus")
	float YawTolerance = 5.f;

	/** 超时兜底（秒）。超时仍未对准也返回成功，避免目标消失或卡死时一直 InProgress。 */
	UPROPERTY(EditAnywhere, Category = "Focus")
	float MaxDuration = 2.f;

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	virtual FString GetStaticDescription() const override;
	virtual uint16 GetInstanceMemorySize() const override;
};
