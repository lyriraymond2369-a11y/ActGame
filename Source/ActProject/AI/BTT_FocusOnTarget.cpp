#include "BTT_FocusOnTarget.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "AIController.h"
#include "GameFramework/Character.h"

UBTT_FocusOnTarget::UBTT_FocusOnTarget()
{
	NodeName = TEXT("Focus On Target");

	// 本任务需要逐帧旋转，开启 Tick；不写黑板、不写状态，运行结束即成功或失败。
	bNotifyTick = true;
	bCreateNodeInstance = false;
}

uint16 UBTT_FocusOnTarget::GetInstanceMemorySize() const
{
	return sizeof(FBTFocusOnTargetMemory);
}

EBTNodeResult::Type UBTT_FocusOnTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	FBTFocusOnTargetMemory* Memory = reinterpret_cast<FBTFocusOnTargetMemory*>(NodeMemory);
	Memory->ElapsedTime = 0.f;

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController == nullptr)
	{
		return EBTNodeResult::Failed;
	}

	ACharacter* Self = Cast<ACharacter>(AIController->GetPawn());
	if (Self == nullptr)
	{
		return EBTNodeResult::Failed;
	}

	// 黑板里的目标键由编辑器选定（通常是 TargetActor）。
	const UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (Blackboard == nullptr || GetSelectedBlackboardKey() == NAME_None)
	{
		return EBTNodeResult::Failed;
	}

	const AActor* Target = Cast<AActor>(Blackboard->GetValueAsObject(GetSelectedBlackboardKey()));
	if (Target == nullptr || Target == Self)
	{
		return EBTNodeResult::Failed;
	}

	// 若当前已对准，直接成功；否则进入 Tick 逐帧旋转。
	const FVector SelfLoc = Self->GetActorLocation();
	FVector ToTarget = Target->GetActorLocation() - SelfLoc;
	ToTarget.Z = 0.f;

	if (!ToTarget.IsNearlyZero())
	{
		const float DeltaYaw = FMath::Abs(FMath::FindDeltaAngleDegrees(Self->GetActorRotation().Yaw, ToTarget.Rotation().Yaw));
		if (DeltaYaw <= YawTolerance)
		{
			return EBTNodeResult::Succeeded;
		}
	}

	return EBTNodeResult::InProgress;
}

void UBTT_FocusOnTarget::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	FBTFocusOnTargetMemory* Memory = reinterpret_cast<FBTFocusOnTargetMemory*>(NodeMemory);
	Memory->ElapsedTime += DeltaSeconds;

	AAIController* AIController = OwnerComp.GetAIOwner();
	const UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	ACharacter* Self = AIController ? Cast<ACharacter>(AIController->GetPawn()) : nullptr;
	const AActor* Target = Blackboard ? Cast<AActor>(Blackboard->GetValueAsObject(GetSelectedBlackboardKey())) : nullptr;

	if (Self == nullptr || Target == nullptr || Target == Self)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
		return;
	}

	const FVector SelfLoc = Self->GetActorLocation();
	FVector ToTarget = Target->GetActorLocation() - SelfLoc;
	ToTarget.Z = 0.f;

	if (ToTarget.IsNearlyZero())
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		return;
	}

	const FRotator CurrentRot = Self->GetActorRotation();
	const FRotator DesiredRot(0.f, ToTarget.Rotation().Yaw, 0.f);
	const float DeltaYaw = FMath::Abs(FMath::FindDeltaAngleDegrees(CurrentRot.Yaw, DesiredRot.Yaw));

	if (DeltaYaw <= YawTolerance || Memory->ElapsedTime >= MaxDuration)
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
		return;
	}

	FRotator NewRot;
	if (RotationSpeedDegPerSec <= 0.f)
	{
		NewRot = DesiredRot;
	}
	else
	{
		NewRot = FMath::RInterpConstantTo(CurrentRot, DesiredRot, DeltaSeconds, RotationSpeedDegPerSec);
	}
	NewRot.Pitch = CurrentRot.Pitch;
	NewRot.Roll = CurrentRot.Roll;

	Self->SetActorRotation(NewRot, ETeleportType::None);
	if (AIController)
	{
		AIController->SetControlRotation(FRotator(0.f, NewRot.Yaw, 0.f));
	}
}

EBTNodeResult::Type UBTT_FocusOnTarget::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	return EBTNodeResult::Aborted;
}

FString UBTT_FocusOnTarget::GetStaticDescription() const
{
	return FString::Printf(TEXT("%s: face blackboard target at %.0f deg/s (tol %.1f deg, max %.1f s)"),
		*Super::GetStaticDescription(), RotationSpeedDegPerSec, YawTolerance, MaxDuration);
}
