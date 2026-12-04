// Fill out your copyright notice in the Description page of Project Settings.

#include "RoomGeneration/Rewards/RewardBubble.h"

#include "RoomGeneration/Rooms/BaseRoom.h"
#include "Components/InventoryComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Data/ItemDataAsset.h"

ARewardBubble::ARewardBubble()
{
	PrimaryActorTick.bCanEverTick = false;

	InteractSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractSphere"));
	InteractSphere->InitSphereRadius(80.f);
	InteractSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractSphere->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	RootComponent = InteractSphere;

	BubbleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BubbleMesh"));
	BubbleMesh->SetupAttachment(RootComponent);
	BubbleMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ARewardBubble::Init(ABaseRoom* InRoom, const FRewardOption& InReward)
{
	OwningRoom = InRoom;
	Reward = InReward;
	OnRewardSet(Reward);
}

UItemDataAsset* ARewardBubble::GetItem() const
{
	return Reward.Item;
}

void ARewardBubble::Interact(AActor* Interactor, UPrimitiveComponent* HitComponent)
{
	if (bPicked || !Reward.Item || !Interactor)
	{
		return;
	}

	UInventoryComponent* Inventory = Interactor->FindComponentByClass<UInventoryComponent>();
	if (!Inventory || !Inventory->AddReward(Reward))
	{
		return;   // no room (slots full): leave the bubble so they can choose another
	}

	bPicked = true;

	if (OwningRoom)
	{
		OwningRoom->OnRewardChosen(this);
	}
	Destroy();
}
