// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Items/Item/ConsumableItem/ConsumableItem.h"


// Sets default values
AConsumableItem::AConsumableItem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AConsumableItem::BeginPlay()
{
	Super::BeginPlay();
}

void AConsumableItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

