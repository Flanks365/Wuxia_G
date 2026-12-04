// Fill out your copyright notice in the Description page of Project Settings.

#include "Combat/StatsComponent.h"

#include "Combat/CombatTags.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

UStatsComponent::UStatsComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	BaseStats.Add(WuxiaTags::Stats_HP, 100.f);
	BaseStats.Add(WuxiaTags::Stats_ATK, 10.f);
	BaseStats.Add(WuxiaTags::Stats_DEF, 0.f);
	BaseStats.Add(WuxiaTags::Stats_SPD, 600.f);
	BaseStats.Add(WuxiaTags::Stats_AttackSpeed, 1.f);
	BaseStats.Add(WuxiaTags::Stats_Range, 150.f);
	BaseStats.Add(WuxiaTags::Stats_CritChance, 0.05f);   // 5%
	BaseStats.Add(WuxiaTags::Stats_CritDamage, 1.5f);    // x1.5
	BaseStats.Add(WuxiaTags::Stats_Lifesteal, 0.f);      // fraction of damage healed
}

void UStatsComponent::BeginPlay()
{
	Super::BeginPlay();
	Recalculate();
}

float UStatsComponent::GetStat(FGameplayTag Stat) const
{
	if (const float* Final = FinalStats.Find(Stat)) return *Final;
	if (const float* Base = BaseStats.Find(Stat)) return *Base;   // before BeginPlay
	return 0.f;
}

float UStatsComponent::GetBaseStat(FGameplayTag Stat) const
{
	const float* Base = BaseStats.Find(Stat);
	return Base ? *Base : 0.f;
}

void UStatsComponent::SetBaseStat(FGameplayTag Stat, float Value)
{
	BaseStats.Add(Stat, Value);
	Recalculate();
}

void UStatsComponent::SetModifierSource(FName SourceId, const TArray<FStatModifier>& Modifiers)
{
	ModifierSources.Add(SourceId, Modifiers);
	Recalculate();
}

void UStatsComponent::RemoveModifierSource(FName SourceId)
{
	if (FTimerHandle* Handle = BuffTimers.Find(SourceId))
	{
		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().ClearTimer(*Handle);
		}
		BuffTimers.Remove(SourceId);
	}

	if (ModifierSources.Remove(SourceId) > 0)
	{
		Recalculate();
	}
}

void UStatsComponent::AddTimedModifierSource(FName SourceId, const TArray<FStatModifier>& Modifiers, float Duration)
{
	SetModifierSource(SourceId, Modifiers);

	if (Duration > 0.f && GetWorld())
	{
		FTimerHandle& Handle = BuffTimers.FindOrAdd(SourceId);
		GetWorld()->GetTimerManager().SetTimer(Handle,
			FTimerDelegate::CreateUObject(this, &UStatsComponent::RemoveModifierSource, SourceId),
			Duration, false);
	}
}

void UStatsComponent::Recalculate()
{
	TMap<FGameplayTag, float> Adds;
	TMap<FGameplayTag, float> Mults;

	for (const TPair<FName, TArray<FStatModifier>>& Source : ModifierSources)
	{
		for (const FStatModifier& Mod : Source.Value)
		{
			if (!Mod.Stat.IsValid()) continue;
			TMap<FGameplayTag, float>& Bucket = (Mod.Op == EStatModOp::Add) ? Adds : Mults;
			Bucket.FindOrAdd(Mod.Stat) += Mod.Value;
		}
	}

	FinalStats = BaseStats;
	for (const TPair<FGameplayTag, float>& Add : Adds) FinalStats.FindOrAdd(Add.Key);
	for (const TPair<FGameplayTag, float>& Mult : Mults) FinalStats.FindOrAdd(Mult.Key);

	for (TPair<FGameplayTag, float>& Stat : FinalStats)
	{
		const float Add = Adds.Contains(Stat.Key) ? Adds[Stat.Key] : 0.f;
		const float Mult = Mults.Contains(Stat.Key) ? Mults[Stat.Key] : 0.f;
		Stat.Value = (Stat.Value + Add) * (1.f + Mult);
	}

	if (bApplySpeedToMovement)
	{
		if (const ACharacter* Character = Cast<ACharacter>(GetOwner()))
		{
			if (UCharacterMovementComponent* Move = Character->GetCharacterMovement())
			{
				Move->MaxWalkSpeed = GetStat(WuxiaTags::Stats_SPD);
			}
		}
	}

	OnStatsChanged.Broadcast();
}
