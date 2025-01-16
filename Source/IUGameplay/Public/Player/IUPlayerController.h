#pragma once
#include "CoreMinimal.h"

#include "IUPlayerController.generated.h"

struct FInputActionValue;
class UInputAction;

UCLASS(Blueprintable, Abstract,
	DisplayName="Player Controller", Category="IU|Gameplay")
class AIUPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, DisplayName="Move Action", Category="Input|Actions")
	TSoftObjectPtr<UInputAction> MoveAction = nullptr;

	UPROPERTY(EditDefaultsOnly, DisplayName="Look Action", Category="Input|Actions")
	TSoftObjectPtr<UInputAction> LookAction = nullptr;

	UPROPERTY(EditDefaultsOnly, DisplayName="Jump Action", Category="Input|Actions")
	TSoftObjectPtr<UInputAction> JumpAction = nullptr;

	virtual void SetupInputComponent() override;

	void MoveInputHandel(const FInputActionValue& RawInput);
	void LookInputHandel(const FInputActionValue& RawInput);
	void JumpInputHandel(const FInputActionValue& RawInput);
};
