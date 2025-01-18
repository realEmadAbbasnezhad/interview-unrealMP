#pragma once
#include "CoreMinimal.h"

#include "GameFramework/Pawn.h"
#include "IUFlyCharacter.generated.h"

UCLASS(Blueprintable, Abstract,
	DisplayName="Fly Character", Category="IU|Gameplay")
class INTERVIEWUNREALMP_API AIUFlyCharacter : public APawn
{
	GENERATED_BODY()
};