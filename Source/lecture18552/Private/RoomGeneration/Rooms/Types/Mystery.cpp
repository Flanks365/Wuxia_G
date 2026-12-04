// Fill out your copyright notice in the Description page of Project Settings.

#include "RoomGeneration/Rooms/Types/Mystery.h"

AMystery::AMystery()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AMystery::OnActivated()
{
	Super::OnActivated();
	ClearRoom();
}
