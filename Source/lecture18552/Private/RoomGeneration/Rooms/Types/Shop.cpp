// Fill out your copyright notice in the Description page of Project Settings.

#include "RoomGeneration/Rooms/Types/Shop.h"

AShop::AShop()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AShop::OnActivated()
{
	Super::OnActivated();
	ClearRoom();
}
