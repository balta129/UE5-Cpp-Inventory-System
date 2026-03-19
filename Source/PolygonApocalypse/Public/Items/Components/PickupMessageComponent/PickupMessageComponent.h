// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PickupMessageComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable)
class POLYGONAPOCALYPSE_API UPickupMessageComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UPickupMessageComponent();
	FString GetPickupMessage() const { return PickupMessage; }

private:
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FString PickupMessage;
};
