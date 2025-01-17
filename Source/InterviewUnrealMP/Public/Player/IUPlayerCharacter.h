#pragma once
#include "CoreMinimal.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Character.h"

class UTimelineComponent;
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
	virtual void BeginPlay() override;
	virtual float TakeDamage(float DamageAmount,
		struct FDamageEvent const& DamageEvent, class AController* EventInstigator,
		AActor* DamageCauser) override;

	//=== VARIABLES ===
	UPROPERTY(Replicated, BlueprintReadOnly)
	FRotator AimRotation = FRotator::ZeroRotator;
	UFUNCTION(Server, Reliable)
	void ServerSetAimRotation(FRotator NewAimRotation);
	void ServerSetAimRotation_Implementation(FRotator NewAimRotation);

	UPROPERTY(Replicated, BlueprintReadOnly)
	float Health = 100.0f;

	//=== COMPONENTS ===
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UTimelineComponent> AimTimeline;
	
	UPROPERTY(EditAnywhere, Category="Input", DisplayName="Aim Timeline Curve")
	UCurveFloat* AimTimelineCurve;
	
	UFUNCTION()
	void UpdateAimTimeline(float Output);
	FOnTimelineFloat UpdateAimFunction;

	UFUNCTION(Server, Reliable)
	void ServerFire(const FVector StartLocation, const FVector ForwardVector);
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnFire(const FVector& ImpactLocation, const FVector& ImpactNormal,
		EPhysicalSurface PhysMaterial, bool bIsHit);
	UFUNCTION(NetMulticast, Reliable)
	void MulticastFire(const FVector ImpactLocation, const FVector ImpactNormal,
		EPhysicalSurface PhysMaterial, bool bIsHit);


	UFUNCTION(BlueprintImplementableEvent)
	void OnDamage(bool isDead);
	
	UFUNCTION(Server, Reliable)
	void ServerDamage(float DamageAmount);
	UFUNCTION(NetMulticast, Reliable)
	void MulticastDamage(bool bIsDead);
};
