#pragma once

#include "CoreMinimal.h"
#include "Items/Item/Structs/ItemInstance.h"
#include "InventoryItems.generated.h"

USTRUCT(BlueprintType)
struct FInventoryItems
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryItems")
	TArray<FItemInstance> InventoryItems;
	
};
