#pragma once

#include "ItemType.generated.h"

UENUM(BlueprintType)
enum class EItemType : uint8
{
	None        UMETA(DisplayName = "None"),
	Equippable  UMETA(DisplayName = "Equippable"),
	Consumable  UMETA(DisplayName = "Consumable"),
};
