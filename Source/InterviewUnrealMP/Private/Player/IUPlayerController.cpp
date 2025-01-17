#include "Player/IUPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputSubsystemInterface.h"
#include "InputAction.h"
#include "GameFramework/Character.h"
#include "InputMappingContext.h"

AIUPlayerController::AIUPlayerController()
{
}

void AIUPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer())->AddMappingContext(
		PlayerMappingContext.LoadSynchronous(), 0);
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);

	EnhancedInputComponent->BindAction(MoveAction.LoadSynchronous(), ETriggerEvent::Triggered,
	                                   this, &AIUPlayerController::MoveInputHandel);
	EnhancedInputComponent->BindAction(LookAction.LoadSynchronous(), ETriggerEvent::Triggered,
	                                   this, &AIUPlayerController::LookInputHandel);
	EnhancedInputComponent->BindAction(JumpAction.LoadSynchronous(), ETriggerEvent::Triggered,
	                                   this, &AIUPlayerController::JumpInputHandel);
}

// ReSharper disable CppMemberFunctionMayBeConst
void AIUPlayerController::MoveInputHandel(const FInputActionValue& RawInput)
{
	const FVector2D InputValue = RawInput.Get<FVector2D>();
	APawn* PlayerPawn = GetPawn();

	PlayerPawn->AddMovementInput(PlayerPawn->GetActorForwardVector(), InputValue.X);
	PlayerPawn->AddMovementInput(PlayerPawn->GetActorRightVector(), InputValue.Y);
}

void AIUPlayerController::LookInputHandel(const FInputActionValue& RawInput)
{
	const FVector2D InputValue = RawInput.Get<FVector2D>();
	APawn* PlayerPawn = GetPawn();

	PlayerPawn->AddControllerYawInput(InputValue.X);
	PlayerPawn->AddControllerPitchInput(InputValue.Y);
}

void AIUPlayerController::JumpInputHandel(const FInputActionValue&)
{
	ACharacter* PlayerCharacter = Cast<ACharacter>(GetPawn());

	PlayerCharacter->Jump();
}

// ReSharper restore CppMemberFunctionMayBeConst
