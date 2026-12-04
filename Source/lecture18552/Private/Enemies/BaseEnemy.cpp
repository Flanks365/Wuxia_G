// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/BaseEnemy.h"

#include "Enemies/EnemyStatsComponent.h"
#include "Components/HealthComponent.h"


ABaseEnemy::ABaseEnemy()
{
	PrimaryActorTick.bCanEverTick = false;

	// Spawned enemies only get an AI controller if this is set; the default
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	EnemyStats = CreateDefaultSubobject<UEnemyStatsComponent>(TEXT("EnemyStats"));
	Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
}

void ABaseEnemy::BeginPlay()
{
	Super::BeginPlay();
}
