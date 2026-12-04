// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RoomGeneration/Rooms/BaseRoom.h"
#include "Shop.generated.h"

/**
 * No enemies and no reward bubbles: clears as soon as it activates,
 * so the portals are there straight away. Room-specific content comes later.
 */
UCLASS()
class LECTURE18552_API AShop : public ABaseRoom
{
	GENERATED_BODY()

public:
	AShop();

protected:
	virtual void OnActivated() override;
};
