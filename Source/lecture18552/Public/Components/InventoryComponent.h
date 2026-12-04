// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Items/ItemTypes.h"
#include "InventoryComponent.generated.h"


class UItemDataAsset;
class UPassiveItemData;
class UActiveItemData;
class UWeaponData;
class UStatsComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryUpdated);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LECTURE18552_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInventoryComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Inventory")
	int32 Capacity = 20;
	
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Inventory")
	TArray<TObjectPtr<UItemDataAsset>> Items;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryUpdated OnInventoryUpdated;
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddItem(UItemDataAsset* Item);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItem(UItemDataAsset* Item);
	
	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetQuantity(UItemDataAsset* Item) const;
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void LoadItems(const TArray<UItemDataAsset*>& SavedItems);
	
	UFUNCTION(BlueprintPure, Category = "Inventory")
	TArray<UItemDataAsset*> GetItems() const;

	// ---------- Run items (GDD 3.1.1) ----------

	// What a reward bubble calls. Routes to EquipWeapon / AddPassive / AddActive.
	// Returns false if there's no room (bubble stays so the player can pick another).
	UFUNCTION(BlueprintCallable, Category = "Inventory|Rewards")
	bool AddReward(const FRewardOption& Reward);

	// Replaces the current weapon (its stats are swapped on the StatsComponent).
	UFUNCTION(BlueprintCallable, Category = "Inventory|Weapon")
	void EquipWeapon(const FWeaponInstance& Weapon);

	UFUNCTION(BlueprintPure, Category = "Inventory|Weapon")
	FWeaponInstance GetEquippedWeapon() const { return EquippedWeapon; }

	// NAME_None if nothing equipped. The generator only drops weapons of this type.
	UFUNCTION(BlueprintPure, Category = "Inventory|Weapon")
	FName GetEquippedWeaponType() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory|Passives")
	bool AddPassive(UPassiveItemData* Item);

	UFUNCTION(BlueprintCallable, Category = "Inventory|Passives")
	bool RemovePassive(UPassiveItemData* Item);

	UFUNCTION(BlueprintPure, Category = "Inventory|Passives")
	TArray<UPassiveItemData*> GetPassives() const;

	UFUNCTION(BlueprintPure, Category = "Inventory|Passives")
	bool HasFreePassiveSlot() const { return Passives.Num() < MaxPassiveSlots; }

	// Meta progression: 4 at the start, up to 7.
	UFUNCTION(BlueprintCallable, Category = "Inventory|Passives")
	void SetMaxPassiveSlots(int32 NewMax);

	UFUNCTION(BlueprintCallable, Category = "Inventory|Actives")
	bool AddActive(UActiveItemData* Item);

	// Heal and/or timed buff, then uses one charge.
	UFUNCTION(BlueprintCallable, Category = "Inventory|Actives")
	bool UseActive(int32 SlotIndex);

	UFUNCTION(BlueprintPure, Category = "Inventory|Actives")
	TArray<FActiveItemSlot> GetActiveSlots() const { return ActiveSlots; }

protected:
	// Optional: rolled as a Common copy and equipped at BeginPlay.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory|Weapon")
	TObjectPtr<UWeaponData> StartingWeapon;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Inventory|Weapon")
	FWeaponInstance EquippedWeapon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory|Passives", meta = (ClampMin = "0", ClampMax = "7"))
	int32 MaxPassiveSlots = 4;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Inventory|Passives")
	TArray<TObjectPtr<UPassiveItemData>> Passives;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory|Actives", meta = (ClampMin = "0"))
	int32 MaxActiveSlots = 2;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Inventory|Actives")
	TArray<FActiveItemSlot> ActiveSlots;

private:
	UStatsComponent* GetStats() const;
	void RefreshPassiveModifiers();
	void BroadcastAcquired(UObject* Item);
};
