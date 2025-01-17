#pragma once
#include "CoreMinimal.h"

#include "GameFramework/GameState.h"
#include "IUGameState.generated.h"

UCLASS(Blueprintable, Abstract,
	DisplayName="Game State", Category="IU|Gameplay")
class INTERVIEWUNREALMP_API AIUGameState : public AGameState
{
	GENERATED_BODY()
};