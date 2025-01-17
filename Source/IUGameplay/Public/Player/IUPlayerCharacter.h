#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "IUPlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class USkeletalMeshComponent;

UCLASS(Blueprintable, Abstract,
	DisplayName="Player Character", Category="IU|Gameplay")
class AIUPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AIUPlayerCharacter();

	//=== COMPONENTS ===
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;
};
