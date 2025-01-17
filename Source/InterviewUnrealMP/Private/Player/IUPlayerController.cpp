#include "Player/IUPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputSubsystemInterface.h"
#include "InputAction.h"
#include "GameFramework/Character.h"
#include "InputMappingContext.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/IUPlayerCharacter.h"

AIUPlayerController::AIUPlayerController()
{
	bReplicates = true;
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

	EnhancedInputComponent->BindAction(FireAction.LoadSynchronous(), ETriggerEvent::Triggered,
	                                   this, &AIUPlayerController::FireInputHandel);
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
	const AIUPlayerCharacter* PlayerCharacter = Cast<AIUPlayerCharacter>(GetPawn());

	PlayerCharacter->GetCharacterMovement()->MaxWalkSpeed = 500;
	PlayerCharacter->AimTimeline->ReverseFromEnd();
}

void AIUPlayerController::AimPressInputHandel(const FInputActionValue& RawInput)
{
	const AIUPlayerCharacter* PlayerCharacter = Cast<AIUPlayerCharacter>(GetPawn());

	PlayerCharacter->GetCharacterMovement()->MaxWalkSpeed = 200;
	PlayerCharacter->AimTimeline->PlayFromStart();
}

void AIUPlayerController::FireInputHandel(const FInputActionValue& RawInput)
{
	AIUPlayerCharacter* PlayerCharacter = Cast<AIUPlayerCharacter>(GetPawn());

	PlayerCharacter->AddControllerYawInput(FMath::RandRange(-2.0f, 2.0f));
	PlayerCharacter->AddControllerPitchInput(FMath::RandRange(-2.0f, 1.0f));

	PlayerCharacter->ServerFire(PlayerCharacter->FollowCamera->GetComponentLocation(),
	           PlayerCharacter->FollowCamera->GetForwardVector());
}

// ReSharper restore CppMemberFunctionMayBeConst
