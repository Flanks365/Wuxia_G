// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Data/ItemDataAsset.h"
#include "Combat/StatTypes.h"
#include "PassiveItemData.generated.h"

class UItemEffect;

/**
 * GDD 3.1.1.2 passive items (Qi Enhancer Pill, Scroll of Lightning, ...).
 * Held in the 4 (up to 7) passive slots; stat modifiers apply while held.
 * Create: Content Browser -> Miscellaneous -> Data Asset -> PassiveItemData.
 */
UCLASS(BlueprintType)
class LECTURE18552_API UPassiveItemData : public UItemDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Passive")
	TArray<FStatModifier> Modifiers;

	// Milestone 4: DOT / AOE / on-hit / on-kill behaviour.
	UPROPERTY(EditDefaultsOnly, Instanced, BlueprintReadOnly, Category = "Passive")
	TArray<TObjectPtr<UItemEffect>> Effects;
};
