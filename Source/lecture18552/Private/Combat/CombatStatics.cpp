// Fill out your copyright notice in the Description page of Project Settings.

#include "Combat/CombatStatics.h"

#include "Combat/CombatTags.h"
#include "Combat/StatsComponent.h"
#include "Components/HealthComponent.h"
#include "GameFramework/Actor.h"

float UCombatStatics::DealDamage(AActor* Source, AActor* Target, float BaseDamage, FGameplayTag DamageType, bool bCanCrit, UObject* Causer)
{
	if (!Target || BaseDamage <= 0.f || Target == Source)
	{
		return 0.f;
	}

	UHealthComponent* Health = Target->FindComponentByClass<UHealthComponent>();
	if (!Health || Health->IsDead())
	{
		return 0.f;
	}

	float Damage = BaseDamage;
	bool bCrit = false;
	if (bCanCrit && Source)
	{
		const float CritChance = GetStatValue(Source, WuxiaTags::Stats_CritChance, 0.f);
		if (CritChance > 0.f && FMath::FRand() < CritChance)
		{
			Damage *= GetStatValue(Source, WuxiaTags::Stats_CritDamage, 1.5f);
			bCrit = true;
		}
	}

	const float Taken = Health->ApplyDamage(Damage, Source, DamageType, bCrit, Causer);

	// Lifesteal only on real hits, never on DOT/AOE ticks.
	if (Taken > 0.f && Source && WuxiaTags::IsDirectHit(DamageType))
	{
		const float Lifesteal = GetStatValue(Source, WuxiaTags::Stats_Lifesteal, 0.f);
		if (Lifesteal > 0.f)
		{
			HealActor(Source, Taken * Lifesteal, Source);
		}
	}

	return Taken;
}

float UCombatStatics::HealActor(AActor* Target, float Amount, AActor* Source)
{
	if (!Target)
	{
		return 0.f;
	}
	UHealthComponent* Health = Target->FindComponentByClass<UHealthComponent>();
	return Health ? Health->Heal(Amount, Source) : 0.f;
}

float UCombatStatics::GetStatValue(const AActor* Actor, FGameplayTag Stat, float Default)
{
	if (!Actor)
	{
		return Default;
	}
	const UStatsComponent* Stats = Actor->FindComponentByClass<UStatsComponent>();
	return Stats ? Stats->GetStat(Stat) : Default;
}
