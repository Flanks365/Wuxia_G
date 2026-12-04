// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "HealthComponent.generated.h"

class UStatsComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnHealthChangedSignature, UHealthComponent*, HealthComp, float, Health, float, HealthDeficit);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDeathSignature, UHealthComponent*, HealthComp, AActor*, Killer);

/**
 * Health for anything that can be hurt (player, enemies, dummies).
 * - If the owner also has a UStatsComponent, Max HP and DEF come from Stats.HP / Stats.DEF.
 * - Otherwise they come from MaxHealth / Defense (enemies get these pushed in by EnemyStatsComponent).
 * Damage normally arrives through UCombatStatics::DealDamage. Unreal's ApplyDamage
 * (what your projectiles use now) still works and is treated as Projectile damage.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class LECTURE18552_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UHealthComponent();

	// Applies DEF, broadcasts Event.Damage.Dealt / Event.Actor.Killed. Returns damage actually taken.
	UFUNCTION(BlueprintCallable, Category = "Health")
	float ApplyDamage(float Amount, AActor* Source, FGameplayTag DamageType, bool bCritical = false, UObject* Causer = nullptr);

	// Returns the amount actually healed. Broadcasts Event.Actor.Healed.
	UFUNCTION(BlueprintCallable, Category = "Health")
	float Heal(float Amount, AActor* Source = nullptr);

	// Sets max HP + DEF and fills health (used by enemies at spawn).
	UFUNCTION(BlueprintCallable, Category = "Health")
	void InitHealth(float NewMaxHealth, float NewDefense);

	// Difficulty scaling: multiplies max and current health.
	UFUNCTION(BlueprintCallable, Category = "Health")
	void ScaleMaxHealth(float Multiplier);

	UFUNCTION(BlueprintPure, Category = "Health") float GetCurrentHealth() const { return CurrentHealth; }
	UFUNCTION(BlueprintPure, Category = "Health") float GetMaxHealth() const { return MaxHealth; }
	UFUNCTION(BlueprintPure, Category = "Health") float GetHealthPercent() const { return MaxHealth > 0.f ? CurrentHealth / MaxHealth : 0.f; }
	UFUNCTION(BlueprintPure, Category = "Health") bool IsDead() const { return bDead; }
	UFUNCTION(BlueprintPure, Category = "Health") float GetDefense() const;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnHealthChangedSignature OnHealthChanged;

	// Hook game over (player) or death animation (enemy) here.
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnDeathSignature OnDeath;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth = 100.0f;

	// Damage taken = Amount * 100 / (100 + DEF). 100 DEF halves damage.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float Defense = 0.0f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Health")
	float CurrentHealth = 0.0f;

	// On for enemies/dummies. UNTICK this on the player.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health|Death")
	bool bDestroyOwnerOnDeath = true;

	// > 0 keeps the body around that long (death montage) before it's destroyed.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health|Death", meta = (ClampMin = "0.0"))
	float DestroyDelay = 0.0f;

	UFUNCTION()
	void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);

	UFUNCTION()
	void HandleStatsChanged();

	UPROPERTY()
	TObjectPtr<UStatsComponent> Stats;

private:
	void Die(AActor* Killer, const FGameplayTag& DamageType);

	bool bInitialized = false;
	bool bDead = false;
};
