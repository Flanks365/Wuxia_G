// Fill out your copyright notice in the Description page of Project Settings.

#include "Combat/CombatTags.h"

namespace WuxiaTags
{
	UE_DEFINE_GAMEPLAY_TAG(Event_Damage_Dealt,  "Event.Damage.Dealt");
	UE_DEFINE_GAMEPLAY_TAG(Event_Actor_Killed,  "Event.Actor.Killed");
	UE_DEFINE_GAMEPLAY_TAG(Event_Actor_Healed,  "Event.Actor.Healed");
	UE_DEFINE_GAMEPLAY_TAG(Event_Item_Acquired, "Event.Item.Acquired");

	UE_DEFINE_GAMEPLAY_TAG(Damage_Type_Melee,      "Damage.Type.Melee");
	UE_DEFINE_GAMEPLAY_TAG(Damage_Type_Projectile, "Damage.Type.Projectile");
	UE_DEFINE_GAMEPLAY_TAG(Damage_Type_DOT,        "Damage.Type.DOT");
	UE_DEFINE_GAMEPLAY_TAG(Damage_Type_AOE,        "Damage.Type.AOE");

	UE_DEFINE_GAMEPLAY_TAG(Stats_HP,          "Stats.HP");
	UE_DEFINE_GAMEPLAY_TAG(Stats_ATK,         "Stats.ATK");
	UE_DEFINE_GAMEPLAY_TAG(Stats_DEF,         "Stats.DEF");
	UE_DEFINE_GAMEPLAY_TAG(Stats_SPD,         "Stats.SPD");
	UE_DEFINE_GAMEPLAY_TAG(Stats_AttackSpeed, "Stats.AttackSpeed");
	UE_DEFINE_GAMEPLAY_TAG(Stats_Range,       "Stats.Range");
	UE_DEFINE_GAMEPLAY_TAG(Stats_CritChance,  "Stats.CritChance");
	UE_DEFINE_GAMEPLAY_TAG(Stats_CritDamage,  "Stats.CritDamage");
	UE_DEFINE_GAMEPLAY_TAG(Stats_Lifesteal,   "Stats.Lifesteal");

	bool IsDirectHit(const FGameplayTag& DamageType)
	{
		return DamageType == Damage_Type_Melee || DamageType == Damage_Type_Projectile;
	}
}
