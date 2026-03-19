#pragma once

#include "WeaponType.generated.h"

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	None    UMETA(DisplayName = "None"),
	Melee   UMETA(DisplayName = "Melee (No Ammo)"),
	Ranged  UMETA(DisplayName = "Ranged (Uses Ammo)")
};
