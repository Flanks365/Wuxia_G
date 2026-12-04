// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/ItemDataAsset.h"
#include "Items/ItemTypes.h"
#include "WeaponData.generated.h"

class UAnimMontage;
class UItemEffect;

/**
 * A weapon TYPE (Sword, later Guandao / Bladefan). Each drop is rolled into an
 * FWeaponInstance with a rarity and random bonuses from PossibleRolls.
 * Create: Data Asset -> WeaponData (e.g. DA_Sword).
 */
UCLASS(BlueprintType)
class LECTURE18552_API UWeaponData : public UItemDataAsset
{
	GENERATED_BODY()

public:
	// "Once a weapon is selected only weapons of that type will drop."
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FName WeaponType = TEXT("Sword");

	// What every copy gives (the Sword's base ATK, AttackSpeed, Range...).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	TArray<FStatModifier> BaseModifiers;

	// Bonus pool. Each roll picks one entry and gives 50-100% of its Value, scaled by rarity.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Rolls")
	TArray<FStatModifier> PossibleRolls;

	// Common = 0 bonus rolls, Uncommon = 1 ... Mythical = 5 (x this).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Rolls", meta = (ClampMin = "0"))
	int32 RollsPerRarityTier = 1;

	// Each tier above Common makes base stats and rolls this much stronger (0.15 = +15%/tier).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Rolls", meta = (ClampMin = "0.0"))
	float StrengthPerRarityTier = 0.15f;

	// Milestone 3: combo montages for the moveset.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Moveset")
	TArray<TObjectPtr<UAnimMontage>> ComboMontages;

	// Milestone 4: effects a roll can add (DOT, AOE, lifesteal, on-kill, on-hit).
	UPROPERTY(EditDefaultsOnly, Instanced, BlueprintReadOnly, Category = "Weapon|Rolls")
	TArray<TObjectPtr<UItemEffect>> PossibleEffects;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	FWeaponInstance RollInstance(EItemRarity InRarity) const;
};
