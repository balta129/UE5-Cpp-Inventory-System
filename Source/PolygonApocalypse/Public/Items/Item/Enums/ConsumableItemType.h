#pragma once

#include "ConsumableItemType.generated.h"

UENUM(BlueprintType)
enum class EConsumableItemType : uint8
{
	None    UMETA(DisplayName = "None"),
	Health  UMETA(DisplayName = "Restore Health"),
	Hunger  UMETA(DisplayName = "Reduce Hunger"),
	Thirst  UMETA(DisplayName = "Reduce Thirst")
};
