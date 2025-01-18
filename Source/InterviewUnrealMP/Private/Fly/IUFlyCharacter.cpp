#include "Fly/IUFlyCharacter.h"

#include "Components/SphereComponent.h"
#include "GameFramework/FloatingPawnMovement.h"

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
