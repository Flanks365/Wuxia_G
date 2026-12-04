// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "StatTypes.generated.h"

UENUM(BlueprintType)
enum class EStatModOp : uint8
{
	Add,        // +Value  (e.g. ATK +5)
	Multiply    // +Value as a fraction (e.g. 0.1 = +10%)
};

/**
 * One stat change granted by a weapon, passive item or buff.
 * Final stat = (Base + all Adds) * (1 + all Multiplies).
 */
USTRUCT(BlueprintType)
struct LECTURE18552_API FStatModifier
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats", meta = (Categories = "Stats"))
	FGameplayTag Stat;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	EStatModOp Op = EStatModOp::Add;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Value = 0.0f;
};
