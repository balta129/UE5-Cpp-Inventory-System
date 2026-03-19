// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/DragDropOperation.h"
#include "Items/Item/Structs/ItemInstance.h"
#include "InventoryDragDropOperation.generated.h"

class UItemSlot;
enum class EWeaponType : uint8;
enum class EArmorType : uint8;
enum class EItemSlotType : uint8;
/**
 * 
 */
UCLASS()
class POLYGONAPOCALYPSE_API UInventoryDragDropOperation : public UDragDropOperation
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FItemInstance ItemInstance;

	UPROPERTY(EditAnywhere, Category = "Inventory")
	int32 Index;

	UPROPERTY(EditAnywhere, Category = "Inventory")
	EItemSlotType SlotType;

	UPROPERTY(EditAnywhere, Category = "Inventory")
	EArmorType ArmorType;

	UPROPERTY(EditAnywhere, Category = "Inventory")
	EWeaponType WeaponType;
	
};
