// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable/Interactable.h"
#include "RoomGeneration/RoomTypes.h"
#include "Doors.generated.h"

class ARoomGenerator;

/**
 * The portal to the next room. Spawned by the room once it's cleared.
 * Give the BP a mesh/Niagara effect that BLOCKS the Visibility channel,
 * otherwise the player's interact sweep can't hit it.
 */
UCLASS()
class LECTURE18552_API ADoors : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ADoors();

	void SetDestination(ERoomType InDest, ARoomGenerator* InGenerator);

	virtual void Interact(AActor* Interactor, UPrimitiveComponent* HitComponent) override;

	UPROPERTY(BlueprintReadOnly, Category = "Doors")
	ERoomType Dest = ERoomType::Combat;

	// Implement in the BP: change colour / sign / icon based on Dest.
	UFUNCTION(BlueprintImplementableEvent, Category = "Doors")
	void OnDestinationSet();

protected:
	UPROPERTY()
	TObjectPtr<ARoomGenerator> Generator;

	bool bUsed = false;
};
