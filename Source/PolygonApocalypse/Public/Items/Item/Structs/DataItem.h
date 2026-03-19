#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Items/Item/Enums/ItemType.h"
#include "Items/Item/Enums/EquippableItemType.h"
#include "Items/Item/Enums/WeaponType.h"
#include "Items/Item/Enums/ArmorType.h"
#include "Items/Item/Enums/ConsumableItemType.h"
#include "DataItem.generated.h"

USTRUCT(BlueprintType)
struct FDataItem : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Base")
    FName ItemID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Base")
    FText ItemName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Base")
    FText Description;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Base")
    EItemType ItemType;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Base")
    UTexture2D* Icon;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Base")
    UStaticMesh* StaticMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Base")
    bool bStackable = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditCondition="bStackable", ClampMin="1", UIMin="1"), Category="Base")
    int32 MaxStackSize = 1;

    /*  Consumable  */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditCondition="ItemType == EItemType::Consumable"), Category="Consumable")
    EConsumableItemType ConsumableType = EConsumableItemType::None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditCondition="ItemType == EItemType::Consumable"), Category="Consumable")
    float EffectValue = 0.f;

    /*  Equippable  */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditCondition="ItemType == EItemType::Equippable"), Category="Equippable")
    EEquippableItemType EquippableType = EEquippableItemType::None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditCondition="EquippableType == EEquippableItemType::Weapon"), Category="Equippable")
    EWeaponType WeaponType = EWeaponType::None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(EditCondition="EquippableType == EEquippableItemType::Armor"), Category="Equippable")
    EArmorType ArmorType = EArmorType::None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite,
       meta=(EditCondition="EquippableType == EEquippableItemType::Armor || EquippableType == EEquippableItemType::Weapon"),
       Category="Equippable")
    float Power = 0.f;
};
