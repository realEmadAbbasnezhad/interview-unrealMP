#pragma once
#include "CoreMinimal.h"

#include "GameFramework/PlayerState.h"
#include "IUPlayerState.generated.h"

UCLASS(Blueprintable, Abstract,
	DisplayName="Player State", Category="IU|Gameplay")
class INTERVIEWUNREALMP_API AIUPlayerState : public APlayerState
{
	GENERATED_BODY()
};