#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Decorators/BTDecorator_BlackboardBase.h"
#include "BTDecorator_DistanceThreshold.generated.h"

/**
 * 距离阈值装饰器（C++ 试点，零蓝图接口依赖）。
 * 在编辑器 BT 里选择黑板浮点键（如 DistanceToTarget / DisToTarget），
 * 判断该距离值 <= Threshold 时返回 true。
 */
UCLASS()
class ACTPROJECT_API UBTDecorator_DistanceThreshold : public UBTDecorator_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTDecorator_DistanceThreshold();

	/** 距离阈值（cm）。 */
	UPROPERTY(EditAnywhere, Category = "Condition")
	float Threshold = 200.f;

	/** 是否带容差（关闭时对阈值做 <= 严格比较，开启时原样用于说明）。 */
	UPROPERTY(EditAnywhere, Category = "Condition")
	bool bIncludeTolerance = false;

protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;
};
