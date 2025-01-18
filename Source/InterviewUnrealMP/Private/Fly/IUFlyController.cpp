#include "Fly/IUFlyController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

AIUFlyController::AIUFlyController()
{
	BlackboardComponent = CreateDefaultSubobject<UBlackboardComponent>(TEXT("BlackboardComponent"));
	BlackboardComponent->RegisterComponent();

	BehaviorTreeComponent = CreateDefaultSubobject<UBehaviorTreeComponent>(TEXT("BehaviorTreeComponent"));
	BehaviorTreeComponent->RegisterComponent();
}

void AIUFlyController::BeginPlay()
{
	Super::BeginPlay();
}

void AIUFlyController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	BlackboardComponent->InitializeBlackboard(*(BehaviorTree->BlackboardAsset));
	BehaviorTreeComponent->StartTree(*BehaviorTree);
}
