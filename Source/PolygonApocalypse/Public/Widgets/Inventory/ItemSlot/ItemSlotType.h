#pragma once

#include "ItemSlotType.generated.h"

UENUM(BlueprintType)
enum class EItemSlotType : uint8
{
	None UMETA(DisplayName = "None"), // 0
	Armor UMETA(DisplayName = "Armor"), // 1
	Inventory UMETA(DisplayName = "Inventory"), // 2
	Weapon UMETA(DisplayName = "Weapon") // 3
};
