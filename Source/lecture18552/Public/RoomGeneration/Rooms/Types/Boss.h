// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RoomGeneration/Rooms/Types/Combat.h"
#include "Boss.generated.h"

/**
 * Same flow as a combat room (spawn, kill all, reward bubbles, portals).
 * Set its SpawnerClass to a spawner that spawns the boss.
 * The generator uses the boss reward pool, and the 3rd boss ends the run.
 */
UCLASS()
class LECTURE18552_API ABoss : public ACombat
{
	GENERATED_BODY()

public:
	ABoss();
};
