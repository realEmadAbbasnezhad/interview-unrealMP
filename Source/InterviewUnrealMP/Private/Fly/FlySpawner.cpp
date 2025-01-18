#include "Fly/FlySpawner.h"
#include "Fly/IUFlyCharacter.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Fly/IUFlyController.h"
#include "Net/UnrealNetwork.h"

AFlySpawner::AFlySpawner()
{
	PrimaryActorTick.bCanEverTick = false;
	SpawnInterval = 5.0f;
	MaxSpawnCount = 10;
	CurrentSpawnCount = 0;
	bReplicates = true;
}

void AFlySpawner::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority())
	{
		GetWorld()->GetTimerManager().SetTimer(SpawnTimerHandle, this, &AFlySpawner::SpawnFly, SpawnInterval, true);
	}
}

void AFlySpawner::SpawnFly()
{
	if (!HasAuthority())
	{
		return;
	}

	if (CurrentSpawnCount >= MaxSpawnCount)
	{
		GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
		return;
	}

	if (FlyClass)
	{
		ServerSpawnFly();
	}
}

void AFlySpawner::ServerSpawnFly_Implementation()
{
	FActorSpawnParameters SpawnParams;

	FVector SpawnLocation = GetActorLocation();
	FRotator SpawnRotation = GetActorRotation();

	AIUFlyCharacter* SpawnedFly = GetWorld()->SpawnActor<AIUFlyCharacter>(
		FlyClass, SpawnLocation, SpawnRotation, SpawnParams);
	AIUFlyController* SpawnedFlyController = GetWorld()->SpawnActor<AIUFlyController>(
		FlyControllerClass, SpawnLocation, SpawnRotation, SpawnParams);
	SpawnedFlyController->Possess(SpawnedFly);
	
	CurrentSpawnCount++;
}
