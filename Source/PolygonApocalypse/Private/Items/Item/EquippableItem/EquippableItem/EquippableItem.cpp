// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Items/Item/EquippableItem/EquippableItem/EquippableItem.h"


// Sets default values
AEquippableItem::AEquippableItem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AEquippableItem::BeginPlay()
{
	Super::BeginPlay();
}

void AEquippableItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

