// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable/Interactable.h"
#include "Items/ItemTypes.h"
#include "RewardBubble.generated.h"

class ABaseRoom;
class UItemDataAsset;
class USphereComponent;
class UStaticMeshComponent;

/**
 * One of the 3 reward choices after a fight. Interact to take the item;
 * the room then removes the other bubbles and opens the portals.
 */
UCLASS()
class LECTURE18552_API ARewardBubble : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ARewardBubble();

	void Init(ABaseRoom* InRoom, const FRewardOption& InReward);

	virtual void Interact(AActor* Interactor, UPrimitiveComponent* HitComponent) override;

	UFUNCTION(BlueprintPure, Category = "Reward")
	FRewardOption GetReward() const { return Reward; }

	UFUNCTION(BlueprintPure, Category = "Reward")
	UItemDataAsset* GetItem() const;

protected:
	// Implement in the BP to show it: Reward.Item has the name/icon, Reward.Rarity the colour,
	// Reward.Weapon.Modifiers the rolled stats when Kind == Weapon.
	UFUNCTION(BlueprintImplementableEvent, Category = "Reward")
	void OnRewardSet(const FRewardOption& NewReward);

	// What the interact sweep hits. Blocks Visibility only, so it never body-blocks the player.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> InteractSphere;

	// The visible bubble. Give it a sphere mesh + translucent material in the BP.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BubbleMesh;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Reward")
	FRewardOption Reward;

	UPROPERTY()
	TObjectPtr<ABaseRoom> OwningRoom;

	bool bPicked = false;
};
