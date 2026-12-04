// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RoomGeneration/Rooms/BaseRoom.h"
#include "Combat.generated.h"

class ABaseEnemy;
class AEnemySpawner;

/**
 * Spawns an enemy spawner at each EnemySpawnPoint when activated,
 * counts every enemy they create, and clears the room when the last one is destroyed.
 */
UCLASS()
class LECTURE18552_API ACombat : public ABaseRoom
{
	GENERATED_BODY()

public:
	ACombat();

	UFUNCTION(BlueprintPure, Category = "Room|Enemies")
	int32 GetEnemiesAlive() const { return AliveEnemies.Num(); }

protected:
	virtual void OnActivated() override;
	virtual bool GivesReward() const override { return true; }
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// One spawner per point. Each spawner rolls its tier and group size as usual.
	UPROPERTY(EditAnywhere, Category = "Room|Enemies", meta = (MakeEditWidget))
	TArray<FTransform> EnemySpawnPoints;

	// Your BP_EnemySpawner (with its tiers filled in).
	UPROPERTY(EditDefaultsOnly, Category = "Room|Enemies")
	TSubclassOf<AEnemySpawner> SpawnerClass;

	UFUNCTION()
	void HandleEnemySpawned(ABaseEnemy* Enemy);

	UFUNCTION()
	void HandleEnemyDestroyed(AActor* DestroyedActor);

	UPROPERTY()
	TArray<TObjectPtr<AEnemySpawner>> SpawnedSpawners;

	UPROPERTY()
	TArray<TObjectPtr<ABaseEnemy>> AliveEnemies;

	bool bSpawningFinished = false;
};
