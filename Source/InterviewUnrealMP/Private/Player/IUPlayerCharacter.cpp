#include "Player/IUPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/TimelineComponent.h"
#include "Fly/IUFlyCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Player/IUPlayerController.h"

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
}

void AIUPlayerCharacter::ServerSetAimRotation_Implementation(FRotator NewAimRotation)
{
	AimRotation = NewAimRotation;
}

void AIUPlayerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AIUPlayerCharacter, AimRotation);
	DOREPLIFETIME(AIUPlayerCharacter, Health);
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

float AIUPlayerCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
                                     class AController* EventInstigator, AActor* DamageCauser)
{
	// Call the base class implementation
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	ServerDamage(ActualDamage);

	return ActualDamage;
}

// ReSharper disable CppMemberFunctionMayBeConst

void AIUPlayerCharacter::UpdateAimTimeline(const float Output)
{
	CameraBoom->SocketOffset = FVector(Output, 75, 75);
}

void AIUPlayerCharacter::MulticastDamage_Implementation(bool isDead)
{
	OnDamage(isDead);

	if (isDead)
	{
		GetMesh()->SetSimulatePhysics(true);
		GetMesh()->SetPhysicsBlendWeight(1);
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		const auto PC = Cast<AIUPlayerController>(GetController());
		if (!PC) return;
		PC->DisableInput(PC);
	}
}

void AIUPlayerCharacter::ServerDamage_Implementation(float DamageAmount)
{
	if (Health <= 0.0f)
	{
		// his been dead
		return;
	}
	Health -= DamageAmount;
	MulticastDamage(Health <= 0.0f);
}

// ReSharper restore CppMemberFunctionMayBeConst

void AIUPlayerCharacter::MulticastFire_Implementation(
	const FVector ImpactLocation, const FVector ImpactNormal, EPhysicalSurface PhysMaterial, const bool bIsHit)
{
	OnFire(ImpactLocation, ImpactNormal, PhysMaterial, bIsHit);
}

void AIUPlayerCharacter::ServerFire_Implementation(const FVector StartLocation, const FVector ForwardVector)
{
	FVector EndLocation = StartLocation + (ForwardVector * 10000.0f);

	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(this);
	CollisionParams.bReturnPhysicalMaterial = true;

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		StartLocation,
		EndLocation,
		ECC_GameTraceChannel1,
		CollisionParams
	);
	DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Red,
	              false, 1.0f, 0, 1.0f);

	if (bHit)
	{
		if (AIUPlayerCharacter* TargetCharacter = Cast<AIUPlayerCharacter>(HitResult.GetActor()); TargetCharacter)
		{
			const float DamageAmount = HitResult.PhysMaterial.Get()->SurfaceType == SurfaceType4 ? 100 : 20;
			UGameplayStatics::ApplyDamage(TargetCharacter, DamageAmount, GetController(),
										  this, UDamageType::StaticClass());
		}
		if (AIUFlyCharacter* TargetCharacter = Cast<AIUFlyCharacter>(HitResult.GetActor()); TargetCharacter)
		{
			const float DamageAmount = HitResult.PhysMaterial.Get()->SurfaceType == SurfaceType4 ? 100 : 20;
			UGameplayStatics::ApplyDamage(TargetCharacter, DamageAmount, GetController(),
										  this, UDamageType::StaticClass());
		}
	}

	UPhysicalMaterial* s = HitResult.PhysMaterial.Get();
	MulticastFire(HitResult.Location, HitResult.Normal,
	              s ? s->SurfaceType : SurfaceType_Default,
	              bHit);
}
