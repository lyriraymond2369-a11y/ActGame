#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Decorators/BTDecorator_BlackboardBase.h"
#include "BTD_TargetOffAngle.generated.h"

/**
 * 侧后方目标装饰器（C++）。
 * 只读黑板 TargetActor；判断自角色朝向与指向目标的 2D 方向夹角 > AngleThreshold。
 * 默认 60°（cos = 0.5），同时覆盖侧移与绕背。
 */
UCLASS()
class ACTPROJECT_API UBTDecorator_TargetOffAngle : public UBTDecorator_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTDecorator_TargetOffAngle();

	/** 角度阈值（度），夹角大于此值返回 true。 */
	UPROPERTY(EditAnywhere, Category = "Condition")
	float AngleThreshold = 60.f;

protected:
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;
	virtual FString GetStaticDescription() const override;
};