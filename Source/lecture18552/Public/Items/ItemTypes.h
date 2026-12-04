// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Combat/StatTypes.h"
#include "ItemTypes.generated.h"

class UItemDataAsset;
class UWeaponData;
class UActiveItemData;

// GDD: "the classic common -> mythical increase"
UENUM(BlueprintType)
enum class EItemRarity : uint8
{
	Common,
	Uncommon,
	Rare,
	Epic,
	Legendary,
	Mythical
};

UENUM(BlueprintType)
enum class ERewardKind : uint8
{
	Weapon,
	Passive,
	Active
};

/**
 * One rolled weapon drop. Two Swords can differ: rarity + rolled modifiers live here,
 * the shared stuff (name, icon, base stats, moveset) lives on the UWeaponData asset.
 */
USTRUCT(BlueprintType)
struct LECTURE18552_API FWeaponInstance
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	TObjectPtr<UWeaponData> Definition;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	EItemRarity Rarity = EItemRarity::Common;

	// Everything this copy grants: base stats + rolled bonuses.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	TArray<FStatModifier> Modifiers;

	bool IsValid() const { return Definition != nullptr; }
};

/** What a reward bubble holds: a weapon roll, a passive or a consumable. */
USTRUCT(BlueprintType)
struct LECTURE18552_API FRewardOption
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Reward")
	ERewardKind Kind = ERewardKind::Passive;

	// Passive/active item, or the weapon's definition (for name/icon).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Reward")
	TObjectPtr<UItemDataAsset> Item;

	// Only used when Kind == Weapon.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Reward")
	FWeaponInstance Weapon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Reward")
	EItemRarity Rarity = EItemRarity::Common;
};

/** One of the 2 active-item slots. Charges = uses left (a 2-use pot adds 2). */
USTRUCT(BlueprintType)
struct LECTURE18552_API FActiveItemSlot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	TObjectPtr<UActiveItemData> Item;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 Charges = 0;
};
