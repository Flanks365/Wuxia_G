// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Combat/CombatEvent.h"
#include "CombatEventSubsystem.generated.h"

/**
 * The event bus (FC2's APlayerCharacter::GamePlayEvent, moved to a world subsystem).
 * Anything can listen or broadcast without finding the player first, and it keeps
 * working after the player dies. Effects (DOT, AOE, on-kill...) listen here.
 *
 * C++:  UCombatEventSubsystem::Get(this)->OnCombatEvent.AddDynamic(...)
 * BP:   Get CombatEventSubsystem -> Bind Event to On Combat Event
 */
UCLASS()
class LECTURE18552_API UCombatEventSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Combat")
	FOnCombatEvent OnCombatEvent;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Broadcast(const FCombatEvent& Event) { OnCombatEvent.Broadcast(Event); }

	static UCombatEventSubsystem* Get(const UObject* WorldContext);
};
