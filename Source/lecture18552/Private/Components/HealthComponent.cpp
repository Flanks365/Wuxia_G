// Fill out your copyright notice in the Description page of Project Settings.

#include "Components/HealthComponent.h"

#include "Combat/CombatEventSubsystem.h"
#include "Combat/CombatTags.h"
#include "Combat/StatsComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Controller.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* MyOwner = GetOwner();
	if (!MyOwner)
	{
		return;
	}

	// Legacy path: UGameplayStatics::ApplyDamage / ApplyRadialDamage still work.
	MyOwner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::HandleTakeAnyDamage);

	Stats = MyOwner->FindComponentByClass<UStatsComponent>();
	if (Stats)
	{
		MaxHealth = Stats->GetStat(WuxiaTags::Stats_HP);
		Stats->OnStatsChanged.AddDynamic(this, &UHealthComponent::HandleStatsChanged);
	}

	if (!bInitialized)
	{
		CurrentHealth = MaxHealth;
		bInitialized = true;
	}
}

float UHealthComponent::GetDefense() const
{
	return Stats ? Stats->GetStat(WuxiaTags::Stats_DEF) : Defense;
}

void UHealthComponent::HandleStatsChanged()
{
	if (!Stats)
	{
		return;
	}

	// A bigger max HP also gives that much current HP (and a smaller one clamps).
	const float NewMax = FMath::Max(1.f, Stats->GetStat(WuxiaTags::Stats_HP));
	const float Delta = NewMax - MaxHealth;
	MaxHealth = NewMax;
	if (!bDead)
	{
		CurrentHealth = FMath::Clamp(CurrentHealth + FMath::Max(0.f, Delta), 0.f, MaxHealth);
	}
	OnHealthChanged.Broadcast(this, CurrentHealth, 0.f);
}

void UHealthComponent::InitHealth(float NewMaxHealth, float NewDefense)
{
	MaxHealth = FMath::Max(1.f, NewMaxHealth);
	Defense = FMath::Max(0.f, NewDefense);
	CurrentHealth = MaxHealth;
	bInitialized = true;
	OnHealthChanged.Broadcast(this, CurrentHealth, 0.f);
}

void UHealthComponent::ScaleMaxHealth(float Multiplier)
{
	if (Multiplier <= 0.f || bDead)
	{
		return;
	}
	MaxHealth *= Multiplier;
	CurrentHealth *= Multiplier;
	OnHealthChanged.Broadcast(this, CurrentHealth, 0.f);
}

float UHealthComponent::ApplyDamage(float Amount, AActor* Source, FGameplayTag DamageType, bool bCritical, UObject* Causer)
{
	if (bDead || Amount <= 0.f)
	{
		return 0.f;
	}

	const float Taken = FMath::Max(1.f, Amount * 100.f / (100.f + FMath::Max(0.f, GetDefense())));
	CurrentHealth = FMath::Clamp(CurrentHealth - Taken, 0.f, MaxHealth);
	OnHealthChanged.Broadcast(this, CurrentHealth, Taken);

	if (UCombatEventSubsystem* Bus = UCombatEventSubsystem::Get(this))
	{
		FCombatEvent Event;
		Event.EventTag = WuxiaTags::Event_Damage_Dealt;
		Event.Source = Source;
		Event.Target = GetOwner();
		Event.Magnitude = Taken;
		Event.DamageType = DamageType;
		Event.bCritical = bCritical;
		Event.Causer = Causer;
		Bus->Broadcast(Event);
	}

	if (CurrentHealth <= 0.f)
	{
		Die(Source, DamageType);
	}
	return Taken;
}

float UHealthComponent::Heal(float Amount, AActor* Source)
{
	if (bDead || Amount <= 0.f)
	{
		return 0.f;
	}

	const float Before = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.f, MaxHealth);
	const float Healed = CurrentHealth - Before;

	if (Healed > 0.f)
	{
		OnHealthChanged.Broadcast(this, CurrentHealth, -Healed);

		if (UCombatEventSubsystem* Bus = UCombatEventSubsystem::Get(this))
		{
			FCombatEvent Event;
			Event.EventTag = WuxiaTags::Event_Actor_Healed;
			Event.Source = Source;
			Event.Target = GetOwner();
			Event.Magnitude = Healed;
			Bus->Broadcast(Event);
		}
	}
	return Healed;
}

void UHealthComponent::Die(AActor* Killer, const FGameplayTag& DamageType)
{
	bDead = true;

	if (UCombatEventSubsystem* Bus = UCombatEventSubsystem::Get(this))
	{
		FCombatEvent Event;
		Event.EventTag = WuxiaTags::Event_Actor_Killed;   // broadcast ONCE (FC2 sent it twice)
		Event.Source = Killer;
		Event.Target = GetOwner();
		Event.DamageType = DamageType;
		Bus->Broadcast(Event);
	}

	OnDeath.Broadcast(this, Killer);

	if (bDestroyOwnerOnDeath && GetOwner())
	{
		if (DestroyDelay > 0.f)
		{
			GetOwner()->SetLifeSpan(DestroyDelay);
		}
		else
		{
			GetOwner()->Destroy();
		}
	}
}

void UHealthComponent::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
	AController* InstigatedBy, AActor* DamageCauser)
{
	// Credit the shooter, not the projectile.
	AActor* Source = DamageCauser ? DamageCauser->GetOwner() : nullptr;
	if (!Source && InstigatedBy)
	{
		Source = InstigatedBy->GetPawn();
	}
	ApplyDamage(Damage, Source, WuxiaTags::Damage_Type_Projectile, false, DamageCauser);
}
