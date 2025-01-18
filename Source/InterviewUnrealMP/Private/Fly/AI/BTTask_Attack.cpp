#include "Fly/AI/BTTask_Attack.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Actor.h"
#include "Player/IUPlayerCharacter.h"

UBTTask_Attack::UBTTask_Attack()
{
	NodeName = "Attack";
}

EBTNodeResult::Type UBTTask_Attack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	//if (const auto S =DetectPlayer(OwnerComp); S)
	//{
	//	DrawDebugSphere(GetWorld(), S->GetActorLocation(), 50, 12,
	//		FColor::Red, false, 1.0f);
//
	//	return EBTNodeResult::Succeeded;
	//}

	return EBTNodeResult::Succeeded;
}

AIUPlayerCharacter* UBTTask_Attack::DetectPlayer(UBehaviorTreeComponent& OwnerComp)
{
	APawn* AIPawn = OwnerComp.GetAIOwner()->GetPawn();

	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(AIPawn);

	GetWorld()->OverlapMultiByChannel(
		Overlaps,
		AIPawn->GetActorLocation() + (AIPawn->GetActorForwardVector() * 50),
		FQuat::Identity,
		ECC_Pawn,
		FCollisionShape::MakeSphere(50),
		QueryParams
	);

	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* OverlappedActor = Overlap.GetActor();
		if (OverlappedActor && OverlappedActor->IsA(AIUPlayerCharacter::StaticClass()))
		{
			return Cast<AIUPlayerCharacter>(OverlappedActor);
		}
	}

	return nullptr;
}
