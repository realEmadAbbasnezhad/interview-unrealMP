#include "Player/IUPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Net/UnrealNetwork.h"

AIUPlayerCharacter::AIUPlayerCharacter()
{
	// setting default properties
	PrimaryActorTick.bCanEverTick = true;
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

	AimTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("AimTimeline"));
	AimTimeline->RegisterComponent();
	AimTimelineCurve = NewObject<UCurveFloat>();
	AimTimelineCurve->FloatCurve.AddKey(0, 0);
	AimTimelineCurve->FloatCurve.AddKey(.1f, 150);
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
		if (GetLocalRole() < ROLE_Authority) ServerSetAimRotation(GetControlRotation());
		else AimRotation = GetControlRotation();
	}
}

void AIUPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	UpdateAimFunction.BindDynamic(this, &AIUPlayerCharacter::UpdateAimTimeline);
	AimTimeline->AddInterpFloat(AimTimelineCurve, UpdateAimFunction);
}

// ReSharper disable CppMemberFunctionMayBeConst

void AIUPlayerCharacter::UpdateAimTimeline(const float Output)
{
	CameraBoom->SocketOffset = FVector(Output, 75, 75);
	UE_LOG(LogTemp, Warning, TEXT("is now: %s"), *CameraBoom->SocketOffset.ToString());
}

// ReSharper restore CppMemberFunctionMayBeConst
