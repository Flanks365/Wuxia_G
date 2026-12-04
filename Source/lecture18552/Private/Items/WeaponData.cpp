// Fill out your copyright notice in the Description page of Project Settings.

#include "Items/WeaponData.h"

FWeaponInstance UWeaponData::RollInstance(EItemRarity InRarity) const
{
	FWeaponInstance Instance;
	Instance.Definition = const_cast<UWeaponData*>(this);
	Instance.Rarity = InRarity;

	const int32 Tier = static_cast<int32>(InRarity);
	const float Strength = 1.f + Tier * StrengthPerRarityTier;

	// Base stats, scaled by rarity (a Mythical Sword hits harder than a Common one).
	for (FStatModifier Mod : BaseModifiers)
	{
		if (Mod.Op == EStatModOp::Add)
		{
			Mod.Value *= Strength;
		}
		Instance.Modifiers.Add(Mod);
	}

	// Random bonus rolls.
	if (PossibleRolls.Num() > 0)
	{
		const int32 NumRolls = Tier * RollsPerRarityTier;
		for (int32 i = 0; i < NumRolls; ++i)
		{
			FStatModifier Roll = PossibleRolls[FMath::RandRange(0, PossibleRolls.Num() - 1)];
			Roll.Value *= FMath::FRandRange(0.5f, 1.f) * Strength;
			Instance.Modifiers.Add(Roll);
		}
	}

	return Instance;
}
