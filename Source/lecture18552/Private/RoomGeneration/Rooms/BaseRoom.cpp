// Fill out your copyright notice in the Description page of Project Settings.

#include "RoomGeneration/Rooms/BaseRoom.h"

#include "RoomGeneration/RoomGenerator.h"
#include "RoomGeneration/Doors/Doors.h"
#include "RoomGeneration/Rewards/RewardBubble.h"
#include "Components/ArrowComponent.h"

ABaseRoom::ABaseRoom()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	PlayerStart = CreateDefaultSubobject<UArrowComponent>(TEXT("PlayerStart"));
	PlayerStart->SetupAttachment(RootComponent);
}

void ABaseRoom::Activate()
{
	if (RoomState != ERoomState::Inactive)
	{
		return;
	}

	RoomState = ERoomState::Active;
	OnActivated();
}

void ABaseRoom::OnActivated()
{
}

void ABaseRoom::ClearRoom()
{
	if (RoomState != ERoomState::Active)
	{
		return;
	}

	// Generator updates its counters first, so portal options are correct later.
	if (Generator)
	{
		Generator->NotifyRoomCleared(this);
	}
	OnRoomCleared.Broadcast(this);

	const bool bRunOver = Generator && Generator->IsRunComplete();

	if (GivesReward() && !bRunOver)
	{
		SpawnRewards();
		if (SpawnedRewards.Num() > 0)
		{
			RoomState = ERoomState::Reward;   // portals wait until a bubble is picked
			return;
		}
	}

	FinishRoom();
}

void ABaseRoom::SpawnRewards()
{
	if (!Generator || !RewardBubbleClass || RewardSpawnPoints.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: reward bubbles skipped (missing generator, bubble class or spawn points)"), *GetName());
		return;
	}

	const TArray<FRewardOption> Rewards = Generator->GetRewardOptions(RewardSpawnPoints.Num());

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	for (int32 i = 0; i < Rewards.Num(); ++i)
	{
		const FTransform SpawnTransform = ToWorld(RewardSpawnPoints[i]);
		if (ARewardBubble* Bubble = GetWorld()->SpawnActor<ARewardBubble>(RewardBubbleClass, SpawnTransform, Params))
		{
			Bubble->Init(this, Rewards[i]);
			SpawnedRewards.Add(Bubble);
		}
	}
}

void ABaseRoom::OnRewardChosen(ARewardBubble* Chosen)
{
	if (RoomState != ERoomState::Reward)
	{
		return;
	}

	// The picked bubble destroys itself; remove the others.
	for (ARewardBubble* Bubble : SpawnedRewards)
	{
		if (IsValid(Bubble) && Bubble != Chosen)
		{
			Bubble->Destroy();
		}
	}
	SpawnedRewards.Reset();

	FinishRoom();
}

void ABaseRoom::FinishRoom()
{
	RoomState = ERoomState::Cleared;
	spawnDoors();
}

void ABaseRoom::spawnDoors()
{
	if (!Generator || !DoorClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: portals skipped (missing generator or door class)"), *GetName());
		return;
	}

	const TArray<ERoomType> Options = Generator->GetPortalOptions();   // empty = run over
	if (Options.Num() > DoorSpawnPoints.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: %d portal options but only %d door spawn points"),
			*GetName(), Options.Num(), DoorSpawnPoints.Num());
	}

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	const int32 Count = FMath::Min(Options.Num(), DoorSpawnPoints.Num());
	for (int32 i = 0; i < Count; ++i)
	{
		if (ADoors* Door = GetWorld()->SpawnActor<ADoors>(DoorClass, ToWorld(DoorSpawnPoints[i]), Params))
		{
			Door->SetDestination(Options[i], Generator);
			SpawnedDoors.Add(Door);
		}
	}
}

void ABaseRoom::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	for (ADoors* Door : SpawnedDoors)
	{
		if (IsValid(Door)) Door->Destroy();
	}
	for (ARewardBubble* Bubble : SpawnedRewards)
	{
		if (IsValid(Bubble)) Bubble->Destroy();
	}
	SpawnedDoors.Reset();
	SpawnedRewards.Reset();

	Super::EndPlay(EndPlayReason);
}
