// Fill out your copyright notice in the Description page of Project Settings.

#include "RoomGeneration/Doors/Doors.h"

#include "RoomGeneration/RoomGenerator.h"

ADoors::ADoors()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ADoors::SetDestination(ERoomType InDest, ARoomGenerator* InGenerator)
{
	Dest = InDest;
	Generator = InGenerator;
	OnDestinationSet();
}

void ADoors::Interact(AActor* Interactor, UPrimitiveComponent* HitComponent)
{
	if (bUsed || !Generator)
	{
		return;
	}
	bUsed = true;

	// The generator destroys the current room, which also destroys this portal.
	Generator->GoToRoom(Dest);
}
