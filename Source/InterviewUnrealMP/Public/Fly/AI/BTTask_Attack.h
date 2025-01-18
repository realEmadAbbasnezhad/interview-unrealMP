#pragma once
#include "CoreMinimal.h"

#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_Attack.generated.h"

class AIUPlayerCharacter;

UCLASS(Blueprintable, DisplayName="Attack Task", Category="IU|Gameplay")
class INTERVIEWUNREALMP_API UBTTask_Attack : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_Attack();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
	AIUPlayerCharacter* DetectPlayer(UBehaviorTreeComponent& OwnerComp);
};