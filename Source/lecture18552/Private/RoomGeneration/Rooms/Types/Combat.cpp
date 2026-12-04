// Fill out your copyright notice in the Description page of Project Settings.

#include "RoomGeneration/Rooms/Types/Combat.h"

#include "Enemies/BaseEnemy.h"
#include "Spawner/EnemySpawner.h"
#include "Components/HealthComponent.h"
#include "RoomGeneration/RoomGenerator.h"

ACombat::ACombat()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ACombat::OnActivated()
{
	if (!SpawnerClass || EnemySpawnPoints.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: no SpawnerClass or EnemySpawnPoints, clearing immediately"), *GetName());
		ClearRoom();
		return;
	}

	for (const FTransform& Point : EnemySpawnPoints)
	{
		const FTransform SpawnTransform = ToWorld(Point);

		// Deferred so we can listen BEFORE its BeginPlay spawns enemies.
		AEnemySpawner* Spawner = GetWorld()->SpawnActorDeferred<AEnemySpawner>(
			SpawnerClass, SpawnTransform, this, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Spawner)
		{
			continue;
		}

		Spawner->OnEnemySpawned.AddDynamic(this, &ACombat::HandleEnemySpawned);
		Spawner->FinishSpawning(SpawnTransform);   // spawns here if bSpawnOnBeginPlay is on
		Spawner->SpawnEnemy();                     // no-op if it already spawned
		SpawnedSpawners.Add(Spawner);
	}

	bSpawningFinished = true;

	// Nothing spawned (empty tiers etc.) -> don't softlock.
	if (AliveEnemies.Num() == 0)
	{
		ClearRoom();
	}
}

void ACombat::HandleEnemySpawned(ABaseEnemy* Enemy)
{
	if (!Enemy)
	{
		return;
	}

	AliveEnemies.Add(Enemy);

	// Cycle 1 = x1, cycle 2 = x1.5, cycle 3 = x2 (RoomGenerator.DifficultyPerCycle).
	if (Generator)
	{
		if (UHealthComponent* Health = Enemy->FindComponentByClass<UHealthComponent>())
		{
			Health->ScaleMaxHealth(Generator->GetDifficultyMultiplier());
		}
	}
	Enemy->OnDestroyed.AddDynamic(this, &ACombat::HandleEnemyDestroyed);
}

void ACombat::HandleEnemyDestroyed(AActor* DestroyedActor)
{
	AliveEnemies.Remove(Cast<ABaseEnemy>(DestroyedActor));

	if (bSpawningFinished && AliveEnemies.Num() == 0)
	{
		ClearRoom();   // only does anything while the room is Active
	}
}

void ACombat::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// Unbind first so destroying leftovers doesn't "clear" a room that's going away.
	for (ABaseEnemy* Enemy : AliveEnemies)
	{
		if (IsValid(Enemy))
		{
			Enemy->OnDestroyed.RemoveDynamic(this, &ACombat::HandleEnemyDestroyed);
			Enemy->Destroy();
		}
	}
	AliveEnemies.Reset();

	for (AEnemySpawner* Spawner : SpawnedSpawners)
	{
		if (IsValid(Spawner)) Spawner->Destroy();
	}
	SpawnedSpawners.Reset();

	Super::EndPlay(EndPlayReason);
}
