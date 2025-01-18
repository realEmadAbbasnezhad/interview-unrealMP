#include "Fly/IUFlyCharacter.h"

#include "Components/SphereComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Net/UnrealNetwork.h"

AIUFlyCharacter::AIUFlyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SphereComponent->SetCollisionProfileName(TEXT("Pawn"));
	SphereComponent->InitSphereRadius(50.0f);
	SphereComponent->RegisterComponent();
	RootComponent = SphereComponent;

	MeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);

	MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComponent"));
}

float AIUFlyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator,
	AActor* DamageCauser)
{
	// Call the base class implementation
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	ServerDamage(ActualDamage);

	return ActualDamage;
}

void AIUFlyCharacter::MulticastDamage_Implementation(bool isDead)
{
	OnDamage(isDead);

	if (isDead)
	{
		MeshComponent->SetSimulatePhysics(true);
		MeshComponent->SetPhysicsBlendWeight(1);
		MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

		SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		// const auto PC = Cast<AIUFlyController>(GetController());
		// if (!PC) return;
		// PC->DisableInput(PC);
	}
}

void AIUFlyCharacter::ServerDamage_Implementation(float DamageAmount)
{
	if (Health <= 0.0f)
	{
		// his been dead
		return;
	}
	Health -= DamageAmount;
	MulticastDamage(Health <= 0.0f);
}

void AIUFlyCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AIUFlyCharacter, Health);
}
