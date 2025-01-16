#include "Player/IUPlayerController.h"

#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "GameFramework/Character.h"

void AIUPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);

	EnhancedInputComponent->BindAction(InputAction_Move.LoadSynchronous(), ETriggerEvent::Triggered,
		this, &AIUPlayerController::InputHandel_Move);
	EnhancedInputComponent->BindAction(InputAction_Look.LoadSynchronous(), ETriggerEvent::Triggered,
		this, &AIUPlayerController::InputHandel_Look);
	EnhancedInputComponent->BindAction(InputAction_Jump.LoadSynchronous(), ETriggerEvent::Triggered,
		this, &AIUPlayerController::InputHandel_Jump);
}

// ReSharper disable CppMemberFunctionMayBeConst
void AIUPlayerController::InputHandel_Move(const FInputActionValue& RawInput)
{
	const FVector2D InputValue = RawInput.Get<FVector2D>();
	APawn* PlayerPawn = GetPawn();

	PlayerPawn->AddMovementInput(PlayerPawn->GetActorForwardVector(), InputValue.X);
	PlayerPawn->AddMovementInput(PlayerPawn->GetActorRightVector(), InputValue.Y);
}

void AIUPlayerController::InputHandel_Look(const FInputActionValue& RawInput)
{
	const FVector2D InputValue = RawInput.Get<FVector2D>();
	APawn* PlayerPawn = GetPawn();

	PlayerPawn->AddControllerYawInput(InputValue.X);
	PlayerPawn->AddControllerPitchInput(InputValue.Y);
}

void AIUPlayerController::InputHandel_Jump(const FInputActionValue&)
{
	ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn());

	PlayerCharacter->Jump();
}
// ReSharper restore CppMemberFunctionMayBeConst
