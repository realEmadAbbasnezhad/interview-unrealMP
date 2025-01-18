#pragma once
#include "CoreMinimal.h"

#include "AIController.h"
class UBehaviorTreeComponent;
class UBlackboardComponent;
class UBehaviorTree;

#include "IUFlyController.generated.h"

UCLASS(Blueprintable, Abstract,
	DisplayName="Fly Controller", Category="IU|Gameplay")
class INTERVIEWUNREALMP_API AIUFlyController : public AAIController
{
	GENERATED_BODY()

public:
	AIUFlyController();
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBehaviorTreeComponent> BehaviorTreeComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UBlackboardComponent> BlackboardComponent;

	UPROPERTY(EditAnywhere, Category=Behavior)
	TObjectPtr<UBehaviorTree> BehaviorTree;
};
