#pragma once
#include "CoreMinimal.h"

#include "GameFramework/GameMode.h"
#include "IUGameMode.generated.h"

UCLASS(Blueprintable, Abstract,
	DisplayName="Game Mode", Category="IU|Gameplay")
class AIUGameMode : public AGameMode
{
	GENERATED_BODY()
};