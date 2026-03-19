#pragma once

#include "ArmorType.generated.h"

UENUM(BlueprintType)
enum class EArmorType : uint8
{
	None      UMETA(DisplayName = "None"),
	Head      UMETA(DisplayName = "Head"),
	Chest     UMETA(DisplayName = "Chest"),
	Legs      UMETA(DisplayName = "Legs"),
	Shoulder  UMETA(DisplayName = "Shoulder"),
	Hands     UMETA(DisplayName = "Hands"),
	Foot      UMETA(DisplayName = "Foot")
};
