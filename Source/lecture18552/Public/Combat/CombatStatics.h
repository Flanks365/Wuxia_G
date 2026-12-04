// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "CombatStatics.generated.h"

/**
 * The one way to hurt or heal something. Melee notifies, projectiles, enemy attacks
 * and item effects should all go through DealDamage so crits, DEF, lifesteal and
 * events are handled the same everywhere.
 */
UCLASS()
class LECTURE18552_API UCombatStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * BaseDamage is the damage before crit/DEF (for player melee: Stats.ATK x the move's multiplier).
	 * Rolls crit from the Source's Stats.CritChance / Stats.CritDamage when bCanCrit.
	 * Applies the Source's Stats.Lifesteal on Melee/Projectile hits.
	 * Returns the damage actually taken (0 if the target can't be hurt).
	 */
	UFUNCTION(BlueprintCallable, Category = "Combat", meta = (DefaultToSelf = "Source"))
	static float DealDamage(AActor* Source, AActor* Target, float BaseDamage, FGameplayTag DamageType, bool bCanCrit = true, UObject* Causer = nullptr);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	static float HealActor(AActor* Target, float Amount, AActor* Source = nullptr);

	// Reads a stat from the actor's UStatsComponent, or Default if it has none.
	UFUNCTION(BlueprintPure, Category = "Combat")
	static float GetStatValue(const AActor* Actor, FGameplayTag Stat, float Default = 0.f);
};
