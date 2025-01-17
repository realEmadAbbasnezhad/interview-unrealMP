#include "Player/IUPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputSubsystemInterface.h"
#include "InputAction.h"
#include "GameFramework/Character.h"
#include "InputMappingContext.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/IUPlayerCharacter.h"

AIUPlayerController::AIUPlayerController()
{
}

void AIUPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (!IsLocalController()) return;

	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer())->AddMappingContext(
		PlayerMappingContext.LoadSynchronous(), 0);
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);

	EnhancedInputComponent->BindAction(MoveAction.LoadSynchronous(), ETriggerEvent::Triggered,
	                                   this, &AIUPlayerController::MoveInputHandel);
	EnhancedInputComponent->BindAction(LookAction.LoadSynchronous(), ETriggerEvent::Triggered,
	                                   this, &AIUPlayerController::LookInputHandel);
	EnhancedInputComponent->BindAction(JumpAction.LoadSynchronous(), ETriggerEvent::Triggered,
	                                   this, &AIUPlayerController::JumpInputHandel);

	EnhancedInputComponent->BindAction(AimAction.LoadSynchronous(), ETriggerEvent::Started,
	                                   this, &AIUPlayerController::AimPressInputHandel);
	EnhancedInputComponent->BindAction(AimAction.LoadSynchronous(), ETriggerEvent::Completed,
	                                   this, &AIUPlayerController::AimReleaseInputHandel);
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

void AIUPlayerController::AimReleaseInputHandel(const FInputActionValue& RawInput)
{
	AIUPlayerCharacter* PlayerCharacter = Cast<AIUPlayerCharacter>(GetPawn());

	PlayerCharacter->GetCharacterMovement()->MaxWalkSpeed = 500;
	PlayerCharacter->AimTimeline->ReverseFromEnd();
	UE_LOG(LogTemp, Warning, TEXT("ReverseFromEnd()"))
}

void AIUPlayerController::AimPressInputHandel(const FInputActionValue& RawInput)
{
	AIUPlayerCharacter* PlayerCharacter = Cast<AIUPlayerCharacter>(GetPawn());

	PlayerCharacter->GetCharacterMovement()->MaxWalkSpeed = 200;
	PlayerCharacter->AimTimeline->PlayFromStart();
	UE_LOG(LogTemp, Warning, TEXT("PlayFromStart()"))
}

// ReSharper restore CppMemberFunctionMayBeConst
