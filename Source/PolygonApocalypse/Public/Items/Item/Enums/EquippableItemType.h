#pragma once

#include "EquippableItemType.generated.h"

UENUM(BlueprintType)
enum class EEquippableItemType : uint8
{
	None    UMETA(DisplayName = "None"),
	Weapon  UMETA(DisplayName = "Weapon"),
	Armor   UMETA(DisplayName = "Armor")
};
