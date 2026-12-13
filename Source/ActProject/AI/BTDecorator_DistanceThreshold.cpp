#include "BTDecorator_DistanceThreshold.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTDecorator_DistanceThreshold::UBTDecorator_DistanceThreshold()
{
	NodeName = TEXT("Distance <= Threshold");

	// 仅作条件读取，不写黑板、不观察变化。
	bNotifyBecomeRelevant = false;
	bNotifyCeaseRelevant = false;
}

bool UBTDecorator_DistanceThreshold::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	const UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (BlackboardComp == nullptr)
	{
		return false;
	}

	const FName KeyName = GetSelectedBlackboardKey();
	if (KeyName == NAME_None)
	{
		return false;
	}

	const float Distance = BlackboardComp->GetValueAsFloat(KeyName);
	return Distance <= Threshold;
}

FString UBTDecorator_DistanceThreshold::GetStaticDescription() const
{
	return FString::Printf(TEXT("%s: %s <= %.1f"),
		*Super::GetStaticDescription(), *GetSelectedBlackboardKey().ToString(), Threshold);
}
