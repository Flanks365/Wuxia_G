// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Combat/StatTypes.h"
#include "StatsComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStatsChanged);

/**
 * The player's stats (GDD 3.3.2 "Character System"). Base values are set in the BP;
 * everything else (weapon, passives, potion buffs) is a named "modifier source".
 * Adding/removing a source recalculates everything, so nothing can drift
 * (fixes FC2's Base/Current/Max confusion). Health itself lives in UHealthComponent.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class LECTURE18552_API UStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UStatsComponent();

	// Final value after all modifiers. Missing stat = 0.
	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetStat(FGameplayTag Stat) const;

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetBaseStat(FGameplayTag Stat) const;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void SetBaseStat(FGameplayTag Stat, float Value);

	// Add or replace everything a source grants ("Weapon", "Passives", "Buff_IronSkin"...).
	UFUNCTION(BlueprintCallable, Category = "Stats")
	void SetModifierSource(FName SourceId, const TArray<FStatModifier>& Modifiers);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void RemoveModifierSource(FName SourceId);

	// Same as SetModifierSource, but removed again after Duration seconds (potion buffs).
	// Using the same SourceId again refreshes the timer instead of stacking.
	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddTimedModifierSource(FName SourceId, const TArray<FStatModifier>& Modifiers, float Duration);

	UPROPERTY(BlueprintAssignable, Category = "Stats")
	FOnStatsChanged OnStatsChanged;

protected:
	virtual void BeginPlay() override;

	// Starting stats. Defaults are filled in the constructor; tune them in the BP.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats", meta = (Categories = "Stats"))
	TMap<FGameplayTag, float> BaseStats;

	// If on, Stats.SPD drives the owning character's MaxWalkSpeed.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
	bool bApplySpeedToMovement = true;

private:
	void Recalculate();

	TMap<FName, TArray<FStatModifier>> ModifierSources;
	TMap<FGameplayTag, float> FinalStats;
	TMap<FName, FTimerHandle> BuffTimers;
};
