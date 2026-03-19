// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Items/Item/Item.h"
#include "ConsumableItem.generated.h"

UCLASS()
class POLYGONAPOCALYPSE_API AConsumableItem : public AItem
{
	GENERATED_BODY()

public:
	AConsumableItem();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
};
