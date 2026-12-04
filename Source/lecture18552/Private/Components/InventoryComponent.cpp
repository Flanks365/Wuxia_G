// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/InventoryComponent.h"

#include "Data/ItemDataAsset.h"
#include "Engine/Engine.h"
#include "Combat/CombatEventSubsystem.h"
#include "Combat/CombatStatics.h"
#include "Combat/CombatTags.h"
#include "Combat/StatsComponent.h"
#include "Items/ActiveItemData.h"
#include "Items/PassiveItemData.h"
#include "Items/WeaponData.h"


// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	if (StartingWeapon && !EquippedWeapon.IsValid())
	{
		EquipWeapon(StartingWeapon->RollInstance(EItemRarity::Common));
	}

	// ...
	
}


// Called every frame
void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                        FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

bool UInventoryComponent::AddItem(UItemDataAsset* Item)
{
	if (!Item)
	{
		return false;
	}
	
	if (Items.Num() >= Capacity)
	{
		UE_LOG(LogTemp, Error, TEXT("Item count exceeds capacity"));
		return false;
	}
	
	Items.Add(Item);
	UE_LOG(LogTemp, Warning, TEXT("Item added"));
	
	if (GEngine)
	{
		FString DebugMessage = FString::Printf(TEXT("Found %s"), *Item->ItemData.DisplayName.ToString());
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, DebugMessage);
	}
	
	OnInventoryUpdated.Broadcast();
	
	return true;
}

bool UInventoryComponent::RemoveItem(UItemDataAsset* Item)
{
	if (!Item)
	{
		return false;
	}
	
	int32 RemoveCount = Items.RemoveSingle(Item);
	
	if (RemoveCount > 0)
	{
		OnInventoryUpdated.Broadcast();
		return true;
	}
	
	return false;
}

int32 UInventoryComponent::GetQuantity(UItemDataAsset* Item) const
{
	if (!Item)
	{
		return 0;
	}

	int32 TotalCount = 0;
	for (const UItemDataAsset* InventoryItem : Items)
	{
		if (InventoryItem == Item)
		{
			TotalCount++;
		}
	}

	return TotalCount;
}

void UInventoryComponent::LoadItems(const TArray<UItemDataAsset*>& SavedItems)
{
	Items.Empty();
	
	for (UItemDataAsset* Item : SavedItems)
	{
		if (!IsValid(Item))
		{
			continue;
		}
		
		Items.Add(Item);
	}
	
	OnInventoryUpdated.Broadcast();
}

TArray<UItemDataAsset*> UInventoryComponent::GetItems() const
{
	return Items;
}


// ---------- Run items ----------

UStatsComponent* UInventoryComponent::GetStats() const
{
	return GetOwner() ? GetOwner()->FindComponentByClass<UStatsComponent>() : nullptr;
}

void UInventoryComponent::BroadcastAcquired(UObject* Item)
{
	if (UCombatEventSubsystem* Bus = UCombatEventSubsystem::Get(this))
	{
		FCombatEvent Event;
		Event.EventTag = WuxiaTags::Event_Item_Acquired;
		Event.Target = GetOwner();
		Event.Causer = Item;
		Bus->Broadcast(Event);
	}
}

bool UInventoryComponent::AddReward(const FRewardOption& Reward)
{
	switch (Reward.Kind)
	{
	case ERewardKind::Weapon:
		if (!Reward.Weapon.IsValid()) return false;
		EquipWeapon(Reward.Weapon);
		return true;

	case ERewardKind::Passive:
		if (UPassiveItemData* Passive = Cast<UPassiveItemData>(Reward.Item))
		{
			return AddPassive(Passive);
		}
		break;

	case ERewardKind::Active:
		if (UActiveItemData* Active = Cast<UActiveItemData>(Reward.Item))
		{
			return AddActive(Active);
		}
		break;
	}

	// Plain item (relic, energy potion): old inventory list.
	return AddItem(Reward.Item);
}

void UInventoryComponent::EquipWeapon(const FWeaponInstance& Weapon)
{
	EquippedWeapon = Weapon;

	if (UStatsComponent* Stats = GetStats())
	{
		Stats->SetModifierSource(TEXT("Weapon"), EquippedWeapon.Modifiers);
	}

	BroadcastAcquired(EquippedWeapon.Definition);
	OnInventoryUpdated.Broadcast();
}

FName UInventoryComponent::GetEquippedWeaponType() const
{
	return EquippedWeapon.IsValid() ? EquippedWeapon.Definition->WeaponType : NAME_None;
}

bool UInventoryComponent::AddPassive(UPassiveItemData* Item)
{
	if (!Item || !HasFreePassiveSlot())
	{
		return false;
	}

	Passives.Add(Item);
	RefreshPassiveModifiers();
	BroadcastAcquired(Item);
	OnInventoryUpdated.Broadcast();
	return true;
}

bool UInventoryComponent::RemovePassive(UPassiveItemData* Item)
{
	if (Passives.RemoveSingle(Item) == 0)
	{
		return false;
	}
	RefreshPassiveModifiers();
	OnInventoryUpdated.Broadcast();
	return true;
}

TArray<UPassiveItemData*> UInventoryComponent::GetPassives() const
{
	TArray<UPassiveItemData*> Result;
	for (UPassiveItemData* Item : Passives)
	{
		Result.Add(Item);
	}
	return Result;
}

void UInventoryComponent::SetMaxPassiveSlots(int32 NewMax)
{
	MaxPassiveSlots = FMath::Clamp(NewMax, 0, 7);
	OnInventoryUpdated.Broadcast();
}

void UInventoryComponent::RefreshPassiveModifiers()
{
	UStatsComponent* Stats = GetStats();
	if (!Stats)
	{
		return;
	}

	TArray<FStatModifier> All;
	for (const UPassiveItemData* Item : Passives)
	{
		if (Item)
		{
			All.Append(Item->Modifiers);
		}
	}
	Stats->SetModifierSource(TEXT("Passives"), All);
}

bool UInventoryComponent::AddActive(UActiveItemData* Item)
{
	if (!Item)
	{
		return false;
	}

	const int32 MaxCharges = Item->MaxStack * Item->UsesPerItem;

	for (FActiveItemSlot& Slot : ActiveSlots)
	{
		if (Slot.Item == Item)
		{
			if (Slot.Charges >= MaxCharges)
			{
				return false;   // already holding the max of this pot
			}
			Slot.Charges = FMath::Min(Slot.Charges + Item->UsesPerItem, MaxCharges);
			BroadcastAcquired(Item);
			OnInventoryUpdated.Broadcast();
			return true;
		}
	}

	if (ActiveSlots.Num() >= MaxActiveSlots)
	{
		return false;   // both slots taken by other pots
	}

	FActiveItemSlot NewSlot;
	NewSlot.Item = Item;
	NewSlot.Charges = Item->UsesPerItem;
	ActiveSlots.Add(NewSlot);

	BroadcastAcquired(Item);
	OnInventoryUpdated.Broadcast();
	return true;
}

bool UInventoryComponent::UseActive(int32 SlotIndex)
{
	if (!ActiveSlots.IsValidIndex(SlotIndex) || !ActiveSlots[SlotIndex].Item)
	{
		return false;
	}

	FActiveItemSlot& Slot = ActiveSlots[SlotIndex];
	const UActiveItemData* Item = Slot.Item;
	AActor* MyOwner = GetOwner();

	if (Item->HealAmount > 0.f)
	{
		UCombatStatics::HealActor(MyOwner, Item->HealAmount, MyOwner);
	}

	if (Item->BuffModifiers.Num() > 0)
	{
		if (UStatsComponent* Stats = GetStats())
		{
			// Same pot again refreshes the timer instead of stacking.
			const FName BuffId(*FString::Printf(TEXT("Buff_%s"), *Item->GetName()));
			Stats->AddTimedModifierSource(BuffId, Item->BuffModifiers, Item->BuffDuration);
		}
	}

	if (--Slot.Charges <= 0)
	{
		ActiveSlots.RemoveAt(SlotIndex);
	}

	OnInventoryUpdated.Broadcast();
	return true;
}
