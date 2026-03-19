// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Items/Item/Item.h"
#include "EquippableItem.generated.h"

UCLASS()
class POLYGONAPOCALYPSE_API AEquippableItem : public AItem
{
	GENERATED_BODY()

public:
	AEquippableItem();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
};
