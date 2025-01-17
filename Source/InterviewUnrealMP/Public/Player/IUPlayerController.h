#pragma once
#include "CoreMinimal.h"

class UInputMappingContext;
class UCameraComponent;
class USpringArmComponent;
struct FInputActionValue;
class UInputAction;
#include "IUPlayerController.generated.h"

UCLASS(Blueprintable, Abstract,
	DisplayName="Player Controller", Category="IU|Gameplay")
class INTERVIEWUNREALMP_API AIUPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AIUPlayerController();
	virtual void SetupInputComponent() override;

	//=== PROPERTIES ===
	UPROPERTY(EditDefaultsOnly, DisplayName="Move Action", Category="Input|Actions")
	TSoftObjectPtr<UInputAction> MoveAction = nullptr;

	UPROPERTY(EditDefaultsOnly, DisplayName="Look Action", Category="Input|Actions")
	TSoftObjectPtr<UInputAction> LookAction = nullptr;

	UPROPERTY(EditDefaultsOnly, DisplayName="Jump Action", Category="Input|Actions")
	TSoftObjectPtr<UInputAction> JumpAction = nullptr;

	UPROPERTY(EditDefaultsOnly, DisplayName="Aim Action", Category="Input|Actions")
	TSoftObjectPtr<UInputAction> AimAction = nullptr;

	UPROPERTY(EditDefaultsOnly, DisplayName="Fire Action", Category="Input|Actions")
	TSoftObjectPtr<UInputAction> FireAction = nullptr;

	UPROPERTY(EditDefaultsOnly, DisplayName="Player Mapping Context", Category="Input")
	TSoftObjectPtr<UInputMappingContext> PlayerMappingContext = nullptr;
	
	void MoveInputHandel(const FInputActionValue& RawInput);
	void LookInputHandel(const FInputActionValue& RawInput);
	void JumpInputHandel(const FInputActionValue& RawInput);
	void AimReleaseInputHandel(const FInputActionValue& RawInput);
	void AimPressInputHandel(const FInputActionValue& RawInput);
	void FireInputHandel(const FInputActionValue& RawInput);

	UFUNCTION(Server, Reliable)
	void ServerFire(const FVector StartLocation, const FVector ForwardVector);
};
