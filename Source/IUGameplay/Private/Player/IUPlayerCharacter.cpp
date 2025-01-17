#include "Player/IUPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Net/UnrealNetwork.h"

AIUPlayerCharacter::AIUPlayerCharacter()
{
	// setting default properties
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	// setup components
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->SocketOffset = FVector(0, 75, 75);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	WeaponMesh->SetupAttachment(GetMesh(), TEXT("gun_socket"));
}

void AIUPlayerCharacter::ServerSetAimRotation_Implementation(FRotator NewAimRotation)
{
	AimRotation = NewAimRotation;
}

void AIUPlayerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AIUPlayerCharacter, AimRotation);
}

void AIUPlayerCharacter::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsLocallyControlled())
        {
            FRotator NewAimRotation = GetControlRotation();
            if (GetLocalRole() < ROLE_Authority)
            {
                UE_LOG(LogTemp, Log, TEXT("Client: Sending AimRotation to server: %s"), *NewAimRotation.ToString());
                ServerSetAimRotation(NewAimRotation);
            }
            else
            {
                UE_LOG(LogTemp, Log, TEXT("Server: Setting AimRotation: %s"), *NewAimRotation.ToString());
                AimRotation = NewAimRotation;
            }
        }
        else
        {
            UE_LOG(LogTemp, Log, TEXT("Not locally controlled. Current AimRotation: %s"), *AimRotation.ToString());
        }
}
