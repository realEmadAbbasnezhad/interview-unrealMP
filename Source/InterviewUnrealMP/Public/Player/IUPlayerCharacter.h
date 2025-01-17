#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"

class UCameraComponent;
class USpringArmComponent;
class USkeletalMeshComponent;
#include "IUPlayerCharacter.generated.h"

UCLASS(Blueprintable, Abstract,
	DisplayName="Player Character", Category="IU|Gameplay")
class INTERVIEWUNREALMP_API AIUPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AIUPlayerCharacter();
	virtual void Tick(float DeltaTime) override;

	//=== VARIABLES ===
	UPROPERTY(Replicated, BlueprintReadOnly)
	FRotator AimRotation = FRotator::ZeroRotator;
	UFUNCTION(Server, Reliable)
	void ServerSetAimRotation(FRotator NewAimRotation);
	void ServerSetAimRotation_Implementation(FRotator NewAimRotation);

	//=== COMPONENTS ===
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;
};
