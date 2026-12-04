// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RoomGeneration/RoomTypes.h"
#include "RoomGeneration/Doors/Doors.h"
#include "RoomGeneration/Rewards/RewardBubble.h"
#include "BaseRoom.generated.h"

class ABaseRoom;
class ARoomGenerator;
class UArrowComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRoomCleared, ABaseRoom*, Room);

// Inactive -> Active (fighting) -> Reward (bubbles up) -> Cleared (portals up)
UENUM(BlueprintType)
enum class ERoomState : uint8 { Inactive, Active, Reward, Cleared };

UCLASS(Abstract)
class LECTURE18552_API ABaseRoom : public AActor
{
	GENERATED_BODY()

public:
	ABaseRoom();

	UFUNCTION(BlueprintCallable, Category = "Room")
	void Activate();

	// Combat rooms call this when every enemy is dead. Callable from BP for testing.
	UFUNCTION(BlueprintCallable, Category = "Room")
	void ClearRoom();

	// Called by the bubble the player picked.
	void OnRewardChosen(ARewardBubble* Chosen);

	void SetGenerator(ARoomGenerator* InGenerator) { Generator = InGenerator; }
	void SetRoomType(ERoomType InType) { RoomType = InType; }

	UFUNCTION(BlueprintPure, Category = "Room")
	ERoomType GetRoomType() const { return RoomType; }

	UFUNCTION(BlueprintPure, Category = "Room")
	ERoomState GetRoomState() const { return RoomState; }

	UArrowComponent* GetPlayerStart() const { return PlayerStart; }

	UPROPERTY(BlueprintAssignable, Category = "Room")
	FOnRoomCleared OnRoomCleared;

protected:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// Override per room type. Default: nothing.
	virtual void OnActivated();

	// Combat and Boss rooms return true.
	virtual bool GivesReward() const { return false; }

	void SpawnRewards();
	void FinishRoom();
	void spawnDoors();

	// Spawn points are stored relative to the room; this turns them into world space.
	FTransform ToWorld(const FTransform& Local) const { return Local * GetActorTransform(); }

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<USceneComponent> Root;

	// Put it ON the floor; the generator lifts the player by their capsule height.
	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UArrowComponent> PlayerStart;

	// Point 0 is used when only one portal is offered, so make it the centre one.
	UPROPERTY(EditAnywhere, Category = "Room|Portals", meta = (MakeEditWidget))
	TArray<FTransform> DoorSpawnPoints;

	UPROPERTY(EditDefaultsOnly, Category = "Room|Portals")
	TSubclassOf<ADoors> DoorClass;

	// Usually 3 points. One bubble spawns per point.
	UPROPERTY(EditAnywhere, Category = "Room|Rewards", meta = (MakeEditWidget))
	TArray<FTransform> RewardSpawnPoints;

	UPROPERTY(EditDefaultsOnly, Category = "Room|Rewards")
	TSubclassOf<ARewardBubble> RewardBubbleClass;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Room")
	ERoomState RoomState = ERoomState::Inactive;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Room")
	ERoomType RoomType = ERoomType::Combat;

	UPROPERTY()
	TObjectPtr<ARoomGenerator> Generator;

	UPROPERTY()
	TArray<TObjectPtr<ADoors>> SpawnedDoors;

	UPROPERTY()
	TArray<TObjectPtr<ARewardBubble>> SpawnedRewards;
};
