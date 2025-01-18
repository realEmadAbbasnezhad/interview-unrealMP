#pragma once
#include "CoreMinimal.h"

#include "GameFramework/Pawn.h"
class USphereComponent;
class UFloatingPawnMovement;
class USkeletalMeshComponent;

#include "IUFlyCharacter.generated.h"

UCLASS(Blueprintable, Abstract,
	DisplayName="Fly Character", Category="IU|Gameplay")
class INTERVIEWUNREALMP_API AIUFlyCharacter : public APawn
{
	GENERATED_BODY()

public:
	AIUFlyCharacter();

	//=== components ===
	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> SphereComponent;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USkeletalMeshComponent> MeshComponent;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UFloatingPawnMovement> MovementComponent;
};