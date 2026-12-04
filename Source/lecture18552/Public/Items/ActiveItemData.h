// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/ItemDataAsset.h"
#include "Combat/StatTypes.h"
#include "ActiveItemData.generated.h"

/**
 * GDD 3.1.1.3 active items (pots). 2 slots, max 2 of each, gone at end of run.
 *  - Pot of Body Rejuvenation: HealAmount > 0, UsesPerItem = 2
 *  - Pot of Speed / Soul Fire / Iron Skin: BuffModifiers (SPD / ATK / DEF) + BuffDuration 30/30/60
 */
UCLASS(BlueprintType)
class LECTURE18552_API UActiveItemData : public UItemDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Active", meta = (ClampMin = "0.0"))
	float HealAmount = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Active")
	TArray<FStatModifier> BuffModifiers;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Active", meta = (ClampMin = "0.0"))
	float BuffDuration = 30.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Active", meta = (ClampMin = "1"))
	int32 UsesPerItem = 1;

	// GDD: "you can hold only 2 of each active item at a time"
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Active", meta = (ClampMin = "1"))
	int32 MaxStack = 2;
};
