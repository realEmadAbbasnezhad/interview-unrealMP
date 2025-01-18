#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "IUFlyController.generated.h"

UCLASS(Blueprintable, Abstract,
	DisplayName="Fly Controller", Category="IU|Gameplay")
class INTERVIEWUNREALMP_API AIUFlyController : public AAIController
{
	GENERATED_BODY()
};