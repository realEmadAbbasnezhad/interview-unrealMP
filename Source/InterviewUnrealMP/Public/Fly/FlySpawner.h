#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FlySpawner.generated.h"

class AIUFlyController;
class AIUFlyCharacter;

UCLASS()
class INTERVIEWUNREALMP_API AFlySpawner : public AActor
{
	GENERATED_BODY()

public:
	AFlySpawner();
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TSubclassOf<AIUFlyCharacter> FlyClass;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TSubclassOf<AIUFlyController> FlyControllerClass;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	float SpawnInterval;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	int32 MaxSpawnCount;

	FTimerHandle SpawnTimerHandle;
	int32 CurrentSpawnCount;

	UFUNCTION(Server, Reliable)
	void ServerSpawnFly();

	void SpawnFly();
};