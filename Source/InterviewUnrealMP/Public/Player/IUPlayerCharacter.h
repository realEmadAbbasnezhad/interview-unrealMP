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

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UTimelineComponent> AimTimeline;
	
	UPROPERTY(EditAnywhere, Category="Input", DisplayName="Aim Timeline Curve")
	UCurveFloat* AimTimelineCurve;
	
	UFUNCTION()
	void UpdateAimTimeline(float Output);
	FOnTimelineFloat UpdateAimFunction;
};
