// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "NativeGameplayTags.h"

/**
 * Every gameplay tag the combat/item code uses, declared in C++.
 * They show up in the editor automatically (no DefaultGameplayTags.ini needed),
 * and a typo is a compile error instead of a silent runtime miss.
 * Use: WuxiaTags::Stats_ATK, WuxiaTags::Event_Damage_Dealt, ...
 */
namespace WuxiaTags
{
	// Events broadcast on UCombatEventSubsystem
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Damage_Dealt);   // Source hit Target for Magnitude (after DEF)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Actor_Killed);   // Source killed Target
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Actor_Healed);   // Target healed for Magnitude
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Event_Item_Acquired);  // Target (player) got an item; Causer = item asset

	// Damage types. Only Melee/Projectile count as "hits" for on-hit effects and lifesteal,
	// so a DOT tick or an AOE can never trigger itself again.
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Melee);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_Projectile);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_DOT);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Type_AOE);

	// Stats (GDD 3.1.1.1)
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stats_HP);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stats_ATK);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stats_DEF);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stats_SPD);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stats_AttackSpeed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stats_Range);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stats_CritChance);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stats_CritDamage);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Stats_Lifesteal);

	// True for damage that should trigger on-hit effects / lifesteal.
	bool IsDirectHit(const FGameplayTag& DamageType);
}
