// Fill out your copyright notice in the Description page of Project Settings.

#include "RoomGeneration/RoomGenerator.h"

#include "RoomGeneration/Rooms/BaseRoom.h"
#include "Components/InventoryComponent.h"
#include "Items/ActiveItemData.h"
#include "Items/PassiveItemData.h"
#include "Items/WeaponData.h"
#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

ARoomGenerator::ARoomGenerator()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ARoomGenerator::BeginPlay()
{
	Super::BeginPlay();

	if (bStartRunOnBeginPlay)
	{
		StartRun();
	}
}

void ARoomGenerator::StartRun()
{
	CurrentCycle = 0;
	RoomsClearedThisCycle = 0;
	bRunComplete = false;

	// Every run opens with a fight.
	GoToRoom(ERoomType::Combat);
}

TSubclassOf<ABaseRoom> ARoomGenerator::PickLayout(ERoomType Type) const
{
	const TArray<TSubclassOf<ABaseRoom>>* Pool = nullptr;
	switch (Type)
	{
	case ERoomType::Combat:  Pool = &CombatRooms;  break;
	case ERoomType::Shop:    Pool = &ShopRooms;    break;
	case ERoomType::Mystery: Pool = &MysteryRooms; break;
	case ERoomType::Boss:    Pool = &BossRooms;    break;
	}

	if (!Pool || Pool->Num() == 0)
	{
		return nullptr;
	}
	return (*Pool)[FMath::RandRange(0, Pool->Num() - 1)];
}

void ARoomGenerator::GoToRoom(ERoomType Type)
{
	const TSubclassOf<ABaseRoom> Layout = PickLayout(Type);
	if (!Layout)
	{
		UE_LOG(LogTemp, Error, TEXT("RoomGenerator: no layouts set for room type %s"),
			*UEnum::GetValueAsString(Type));
		return;
	}

	// Alternate between two slots so the old room is never where the new one spawns.
	const FVector Location = GetActorLocation() + FVector((RoomsSpawned % 2) * RoomSpacing, 0.f, 0.f);

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ABaseRoom* NewRoom = GetWorld()->SpawnActor<ABaseRoom>(Layout, Location, GetActorRotation(), Params);
	if (!NewRoom)
	{
		return;
	}
	++RoomsSpawned;

	NewRoom->SetGenerator(this);
	NewRoom->SetRoomType(Type);

	// Teleport the player onto the new room's PlayerStart arrow (arrow sits on the floor).
	if (ACharacter* Player = UGameplayStatics::GetPlayerCharacter(this, 0))
	{
		const FTransform Start = NewRoom->GetPlayerStart()->GetComponentTransform();
		const float HalfHeight = Player->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		const FVector Target = Start.GetLocation() + FVector(0.f, 0.f, HalfHeight + 5.f);

		Player->GetCharacterMovement()->StopMovementImmediately();
		Player->SetActorLocationAndRotation(Target, FRotator(0.f, Start.Rotator().Yaw, 0.f),
			false, nullptr, ETeleportType::TeleportPhysics);

		if (AController* PC = Player->GetController())
		{
			PC->SetControlRotation(FRotator(0.f, Start.Rotator().Yaw, 0.f));
		}
	}

	// Old room (and its portals, bubbles, enemies) goes away.
	if (CurrentRoom)
	{
		CurrentRoom->Destroy();
	}

	CurrentRoom = NewRoom;
	CurrentType = Type;
	CurrentRoom->Activate();
}

void ARoomGenerator::NotifyRoomCleared(ABaseRoom* Room)
{
	if (Room != CurrentRoom || bRunComplete)
	{
		return;
	}

	if (CurrentType == ERoomType::Boss)
	{
		++CurrentCycle;
		RoomsClearedThisCycle = 0;

		if (CurrentCycle >= TotalCycles)
		{
			bRunComplete = true;
			OnRunCompleted.Broadcast();
		}
	}
	else
	{
		++RoomsClearedThisCycle;
	}
}

TArray<ERoomType> ARoomGenerator::GetPortalOptions() const
{
	if (bRunComplete)
	{
		return {};
	}

	// Cycle's rooms are done -> boss only.
	if (RoomsClearedThisCycle >= RoomsPerCycle)
	{
		return { ERoomType::Boss };
	}

	TArray<ERoomType> Pool = { ERoomType::Combat, ERoomType::Shop, ERoomType::Mystery };

	// No shop twice in a row.
	if (CurrentType == ERoomType::Shop)
	{
		Pool.Remove(ERoomType::Shop);
	}

	// Shuffle, then keep 1-2.
	for (int32 i = Pool.Num() - 1; i > 0; --i)
	{
		Pool.Swap(i, FMath::RandRange(0, i));
	}
	Pool.SetNum(FMath::Min(FMath::RandRange(1, 2), Pool.Num()));
	return Pool;
}

EItemRarity ARoomGenerator::RollRarity(int32 BonusTiers) const
{
	float Total = 0.f;
	for (const float W : RarityWeights) Total += FMath::Max(0.f, W);

	int32 Tier = 0;
	if (Total > 0.f)
	{
		float Roll = FMath::FRandRange(0.f, Total);
		for (int32 i = 0; i < RarityWeights.Num(); ++i)
		{
			Roll -= FMath::Max(0.f, RarityWeights[i]);
			if (Roll <= 0.f) { Tier = i; break; }
		}
	}

	const int32 MaxTier = static_cast<int32>(EItemRarity::Mythical);
	return static_cast<EItemRarity>(FMath::Clamp(Tier + BonusTiers, 0, MaxTier));
}

TArray<FRewardOption> ARoomGenerator::GetRewardOptions(int32 Count) const
{
	TArray<FRewardOption> Result;
	const int32 Bonus = (CurrentType == ERoomType::Boss) ? BossRarityBonus : 0;

	// GDD: once a weapon is picked, only that weapon type drops.
	FName WeaponType = NAME_None;
	if (const APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		if (const UInventoryComponent* Inventory = Player->FindComponentByClass<UInventoryComponent>())
		{
			WeaponType = Inventory->GetEquippedWeaponType();
		}
	}
	TArray<UWeaponData*> Weapons;
	for (UWeaponData* Weapon : WeaponPool)
	{
		if (Weapon && (WeaponType.IsNone() || Weapon->WeaponType == WeaponType))
		{
			Weapons.Add(Weapon);
		}
	}

	TSet<const UItemDataAsset*> Used;   // no two bubbles with the same passive/pot

	// Passive closest to the rolled rarity (same tier first, then lower, then higher).
	auto PickPassive = [&](EItemRarity Rarity) -> UPassiveItemData*
	{
		TArray<UPassiveItemData*> Best;
		int32 BestDistance = MAX_int32;
		for (UPassiveItemData* Item : PassivePool)
		{
			if (!Item || Used.Contains(Item)) continue;
			int32 Distance = static_cast<int32>(Item->Rarity) - static_cast<int32>(Rarity);
			Distance = Distance > 0 ? Distance * 2 : -Distance;   // prefer lower over higher
			if (Distance < BestDistance) { BestDistance = Distance; Best.Reset(); }
			if (Distance == BestDistance) Best.Add(Item);
		}
		return Best.Num() > 0 ? Best[FMath::RandRange(0, Best.Num() - 1)] : nullptr;
	};

	auto PickActive = [&]() -> UActiveItemData*
	{
		TArray<UActiveItemData*> Free;
		for (UActiveItemData* Item : ActivePool)
		{
			if (Item && !Used.Contains(Item)) Free.Add(Item);
		}
		return Free.Num() > 0 ? Free[FMath::RandRange(0, Free.Num() - 1)] : nullptr;
	};

	for (int32 Attempt = 0; Result.Num() < Count && Attempt < Count * 10; ++Attempt)
	{
		const float W = Weapons.Num() > 0 ? WeaponWeight : 0.f;
		const float P = PassivePool.Num() > 0 ? PassiveWeight : 0.f;
		const float A = ActivePool.Num() > 0 ? ActiveWeight : 0.f;
		if (W + P + A <= 0.f) break;

		const float Roll = FMath::FRandRange(0.f, W + P + A);
		const EItemRarity Rarity = RollRarity(Bonus);

		FRewardOption Option;
		Option.Rarity = Rarity;

		if (Roll < W)
		{
			UWeaponData* Weapon = Weapons[FMath::RandRange(0, Weapons.Num() - 1)];
			Option.Kind = ERewardKind::Weapon;
			Option.Item = Weapon;
			Option.Weapon = Weapon->RollInstance(Rarity);
		}
		else if (Roll < W + P)
		{
			UPassiveItemData* Passive = PickPassive(Rarity);
			if (!Passive) continue;
			Option.Kind = ERewardKind::Passive;
			Option.Item = Passive;
			Option.Rarity = Passive->Rarity;
			Used.Add(Passive);
		}
		else
		{
			UActiveItemData* Active = PickActive();
			if (!Active) continue;
			Option.Kind = ERewardKind::Active;
			Option.Item = Active;
			Option.Rarity = Active->Rarity;
			Used.Add(Active);
		}

		Result.Add(Option);
	}

	return Result;
}
