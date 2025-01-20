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
	virtual float TakeDamage(float DamageAmount,
		FDamageEvent const& DamageEvent, AController* EventInstigator,
		AActor* DamageCauser) override;

	//=== components ===
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<USphereComponent> SphereComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> MeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UFloatingPawnMovement> MovementComponent;

	//=== variables ===
	UPROPERTY(Replicated, BlueprintReadOnly)
	float Health = 100.0f;

	UPROPERTY(BlueprintReadWrite)
	AActor* FlyToDestination = nullptr;

	UFUNCTION(BlueprintImplementableEvent)
	void OnDamage(bool isDead);
	
	UFUNCTION(Server, Reliable)
	void ServerDamage(float DamageAmount);
	UFUNCTION(NetMulticast, Reliable)
	void MulticastDamage(bool bIsDead);
};