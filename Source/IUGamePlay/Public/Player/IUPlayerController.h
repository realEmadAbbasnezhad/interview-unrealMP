#pragma once
#include "CoreMinimal.h"
class UInputAction;
struct FInputActionValue;

#include "IUPlayerController.generated.h"

UCLASS(Blueprintable, Abstract,
	DisplayName="Player Controller", Category="IU")
class AIUPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void SetupInputComponent() override;
	
	UPROPERTY(EditDefaultsOnly, DisplayName="Move", Category = "Input|Action")
	TSoftObjectPtr<UInputAction> InputAction_Move = nullptr;

	UPROPERTY(EditDefaultsOnly, DisplayName="Look", Category = "Input|Action")
	TSoftObjectPtr<UInputAction> InputAction_Look = nullptr;
	
	UPROPERTY(EditDefaultsOnly, DisplayName="Jump", Category = "Input|Action")
	TSoftObjectPtr<UInputAction> InputAction_Jump = nullptr;

	void InputHandel_Move(const FInputActionValue& RawInput);
	void InputHandel_Look(const FInputActionValue& RawInput);
	void InputHandel_Jump(const FInputActionValue& RawInput);
};
