// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Structs/ItemInstance.h"
#include "Item.generated.h"

class UHighlatableStaticMeshComponent;

UCLASS()
class POLYGONAPOCALYPSE_API AItem : public AActor
{
	GENERATED_BODY()

public:
	AItem();
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FItemInstance ItemInstance;

	UFUNCTION(BlueprintNativeEvent)
	void UpdateItemVisual();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	UHighlatableStaticMeshComponent* HighlatableStaticMeshComponent;
	
};
