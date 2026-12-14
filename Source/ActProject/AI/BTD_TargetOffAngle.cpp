#include "BTD_TargetOffAngle.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetSystemLibrary.h"

UBTDecorator_TargetOffAngle::UBTDecorator_TargetOffAngle()
{
	NodeName = TEXT("Target Off Angle > Threshold");

	bNotifyBecomeRelevant = false;
	bNotifyCeaseRelevant = false;
}

bool UBTDecorator_TargetOffAngle::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{

	
	const AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController == nullptr)
	{
		return false;
	}
	const ACharacter* Self = Cast<ACharacter>(AIController->GetPawn());
	if (Self == nullptr)
	{
		return false;
	}
	const UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (Blackboard == nullptr)
	{
		return false;
	}

	const FName KeyName = GetSelectedBlackboardKey();
	if (KeyName == NAME_None)
	{
		return false;
	}
	const AActor* Target = Cast<AActor>(Blackboard->GetValueAsObject(KeyName));
	if (Target == nullptr || Target == Self)
	{
		return false;
	}
	const FVector SelfForward = Self->GetActorForwardVector();
	const FVector ToTarget = Target->GetActorLocation() - Self->GetActorLocation();
	if (ToTarget.IsNearlyZero())
	{
		return false;
	}
	// 只取水平分量，避免高度差影响夹角。
	const FVector SelfForward2D = FVector(SelfForward.X, SelfForward.Y, 0.f).GetSafeNormal();
	const FVector ToTarget2D = FVector(ToTarget.X, ToTarget.Y, 0.f).GetSafeNormal();

	const float CosAngle = FVector::DotProduct(SelfForward2D, ToTarget2D);
	const float AngleDeg = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(CosAngle, -1.f, 1.f)));

	return AngleDeg > AngleThreshold;
}

FString UBTDecorator_TargetOffAngle::GetStaticDescription() const
{
	return FString::Printf(TEXT("%s: Target angle > %.1f°"), *Super::GetStaticDescription(), AngleThreshold);
}