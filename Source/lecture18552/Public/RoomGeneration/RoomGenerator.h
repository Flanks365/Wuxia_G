// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RoomGeneration/RoomTypes.h"
#include "Items/ItemTypes.h"
#include "RoomGenerator.generated.h"

class ABaseRoom;
class UPassiveItemData;
class UActiveItemData;
class UWeaponData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRunCompleted);

/**
 * Runs a whole run: 3 cycles of (3 rooms -> 1 boss). The 3rd boss ends the run.
 * Place ONE in the level. Rooms spawn at this actor's location and at
 * +RoomSpacing on X, alternating, so the navmesh only has to cover two slots.
 */
UCLASS()
class LECTURE18552_API ARoomGenerator : public AActor
{
	GENERATED_BODY()

public:
	ARoomGenerator();

	UFUNCTION(BlueprintCallable, Category = "Run")
	void StartRun();

	// Called by a portal when the player uses it.
	UFUNCTION(BlueprintCallable, Category = "Run")
	void GoToRoom(ERoomType Type);

	// Called by the room when its portals should appear. Empty = run is over.
	UFUNCTION(BlueprintCallable, Category = "Run")
	TArray<ERoomType> GetPortalOptions() const;

	// Count different rewards for the bubbles: each is a weapon roll, a passive or a pot.
	UFUNCTION(BlueprintCallable, Category = "Run")
	TArray<FRewardOption> GetRewardOptions(int32 Count) const;

	// Weighted rarity roll (+ bonus tiers for boss rooms).
	UFUNCTION(BlueprintCallable, Category = "Run")
	EItemRarity RollRarity(int32 BonusTiers = 0) const;

	// Called by the room the moment it is cleared (before rewards/portals).
	void NotifyRoomCleared(ABaseRoom* Room);

	UFUNCTION(BlueprintPure, Category = "Run")
	bool IsRunComplete() const { return bRunComplete; }

	UFUNCTION(BlueprintPure, Category = "Run")
	int32 GetCycle() const { return CurrentCycle; }   // 0, 1, 2

	UFUNCTION(BlueprintPure, Category = "Run")
	int32 GetRoomsClearedThisCycle() const { return RoomsClearedThisCycle; }

	UFUNCTION(BlueprintPure, Category = "Run")
	ERoomType GetCurrentRoomType() const { return CurrentType; }

	UFUNCTION(BlueprintPure, Category = "Run")
	float GetDifficultyMultiplier() const { return 1.0f + CurrentCycle * DifficultyPerCycle; }

	// Hook the victory screen to this.
	UPROPERTY(BlueprintAssignable, Category = "Run")
	FOnRunCompleted OnRunCompleted;

protected:
	virtual void BeginPlay() override;

	// One BP per layout. A random layout of the right type is picked each time.
	UPROPERTY(EditAnywhere, Category = "Run|Layouts")
	TArray<TSubclassOf<ABaseRoom>> CombatRooms;

	UPROPERTY(EditAnywhere, Category = "Run|Layouts")
	TArray<TSubclassOf<ABaseRoom>> ShopRooms;

	UPROPERTY(EditAnywhere, Category = "Run|Layouts")
	TArray<TSubclassOf<ABaseRoom>> MysteryRooms;

	UPROPERTY(EditAnywhere, Category = "Run|Layouts")
	TArray<TSubclassOf<ABaseRoom>> BossRooms;

	// ---- Reward pools (GDD: "weapon, passive item or consumable") ----
	UPROPERTY(EditAnywhere, Category = "Run|Rewards")
	TArray<TObjectPtr<UWeaponData>> WeaponPool;

	UPROPERTY(EditAnywhere, Category = "Run|Rewards")
	TArray<TObjectPtr<UPassiveItemData>> PassivePool;

	UPROPERTY(EditAnywhere, Category = "Run|Rewards")
	TArray<TObjectPtr<UActiveItemData>> ActivePool;

	// Chance of each bubble being each kind (relative weights).
	UPROPERTY(EditAnywhere, Category = "Run|Rewards", meta = (ClampMin = "0.0"))
	float WeaponWeight = 25.f;

	UPROPERTY(EditAnywhere, Category = "Run|Rewards", meta = (ClampMin = "0.0"))
	float PassiveWeight = 50.f;

	UPROPERTY(EditAnywhere, Category = "Run|Rewards", meta = (ClampMin = "0.0"))
	float ActiveWeight = 25.f;

	// Relative weight per rarity: Common, Uncommon, Rare, Epic, Legendary, Mythical.
	UPROPERTY(EditAnywhere, Category = "Run|Rewards")
	TArray<float> RarityWeights = { 50.f, 25.f, 13.f, 7.f, 4.f, 1.f };

	// Boss rewards roll this many tiers higher.
	UPROPERTY(EditAnywhere, Category = "Run|Rewards", meta = (ClampMin = "0"))
	int32 BossRarityBonus = 1;

	UPROPERTY(EditAnywhere, Category = "Run", meta = (ClampMin = "1"))
	int32 RoomsPerCycle = 3;

	UPROPERTY(EditAnywhere, Category = "Run", meta = (ClampMin = "1"))
	int32 TotalCycles = 3;

	UPROPERTY(EditAnywhere, Category = "Run", meta = (ClampMin = "0.0"))
	float DifficultyPerCycle = 0.5f;

	// Distance between the two room slots. Must be bigger than your largest room.
	UPROPERTY(EditAnywhere, Category = "Run", meta = (ClampMin = "0.0"))
	float RoomSpacing = 20000.f;

	UPROPERTY(EditAnywhere, Category = "Run")
	bool bStartRunOnBeginPlay = true;

private:
	TSubclassOf<ABaseRoom> PickLayout(ERoomType Type) const;

	UPROPERTY()
	TObjectPtr<ABaseRoom> CurrentRoom;

	ERoomType CurrentType = ERoomType::Combat;
	int32 CurrentCycle = 0;
	int32 RoomsClearedThisCycle = 0;
	int32 RoomsSpawned = 0;
	bool bRunComplete = false;
};
