// Fill out your copyright notice in the Description page of Project Settings.

#include "Combat/CombatEventSubsystem.h"

#include "Engine/Engine.h"
#include "Engine/World.h"

UCombatEventSubsystem* UCombatEventSubsystem::Get(const UObject* WorldContext)
{
	if (!WorldContext || !GEngine)
	{
		return nullptr;
	}

	const UWorld* World = GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull);
	return World ? World->GetSubsystem<UCombatEventSubsystem>() : nullptr;
}
