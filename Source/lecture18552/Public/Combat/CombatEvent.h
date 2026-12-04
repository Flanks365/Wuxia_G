// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "CombatEvent.generated.h"

/**
 * Ported from Final_Corpse_2's FGameplayEventData (Tag / Actor / Target / Magnitude),
 * plus DamageType, bCritical and Causer. Renamed so it can never clash with
 * the engine's GAS struct of the same name if that plugin is ever turned on.
 */
USTRUCT(BlueprintType)
struct LECTURE18552_API FCombatEvent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	FGameplayTag EventTag;

	// Who caused it (player or enemy).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	TObjectPtr<AActor> Source;

	// Who it happened to.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	TObjectPtr<AActor> Target;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float Magnitude = 0.0f;

	// Damage.Type.* for damage/kill events.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	FGameplayTag DamageType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bCritical = false;

	// The weapon / item / effect responsible, if any.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	TObjectPtr<UObject> Causer;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCombatEvent, const FCombatEvent&, Event);
