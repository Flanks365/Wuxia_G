// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ItemEffect.generated.h"

/**
 * Base for item/weapon effects (DOT, AOE, lifesteal procs, on-kill...). Milestone 4.
 * Subclasses listen to UCombatEventSubsystem in OnEquipped and stop in OnUnequipped,
 * same idea as FC2's UItemEffect, but on the world bus instead of the player.
 * Added inline on an item asset (Instanced), so each item carries its own tuned values.
 */
UCLASS(Abstract, Blueprintable, EditInlineNew, DefaultToInstanced)
class LECTURE18552_API UItemEffect : public UObject
{
	GENERATED_BODY()

public:
	virtual void OnEquipped(AActor* InOwner) { EffectOwner = InOwner; }
	virtual void OnUnequipped(AActor* InOwner) { EffectOwner = nullptr; }

protected:
	UPROPERTY(Transient)
	TObjectPtr<AActor> EffectOwner;
};
