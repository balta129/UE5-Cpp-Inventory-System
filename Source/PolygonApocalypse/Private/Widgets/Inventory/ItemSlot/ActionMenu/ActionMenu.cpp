// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Widgets/Inventory/ItemSlot/ActionMenu/ActionMenu.h"

#include "Components/Button.h"
#include "Components/InventoryComponent/InventoryComponent.h"
#include "Components/StatComponent/StatComponent.h"
#include "Items/Item/Item.h"
#include "Items/Item/Structs/DataItem.h"
#include "Kismet/GameplayStatics.h"
#include "Sheriff/Sheriff.h"
#include "Widgets/Inventory/InventoryPage/InventoryPage.h"
#include "Components/InventoryComponent/Widgets/ItemPick.h"

void UActionMenu::NativePreConstruct()
{
	Super::NativePreConstruct();
	this->LoadItemDataTable();
}

void UActionMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	this->InitializeOwner();
	this->UseButton->OnClicked.AddDynamic(this, &UActionMenu::UseButtonActive);
	this->DropButton->OnClicked.AddDynamic(this, &UActionMenu::DropButtonActive);
	this->CancelButton->OnClicked.AddDynamic(this, &UActionMenu::CancelButtonActive);
}

void UActionMenu::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);
	if (IsInViewport())
	{
		RemoveFromParent();
	}
}

void UActionMenu::LoadItemDataTable()
{
	this->ItemDataTable = LoadObject<UDataTable>(
		nullptr, TEXT("/Game/PolygonApocalypse/Items/DataTables/DT_DataItem.DT_DataItem"));
	if (!IsValid(this->ItemDataTable))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load DataTable: DT_DataItem"));
	}
}

void UActionMenu::InitializeOwner()
{
	this->Sheriff = Cast<ASheriff>(UGameplayStatics::GetPlayerCharacter(this, 0));
}

void UActionMenu::UseButtonActive()
{
	UE_LOG(LogTemp, Warning, TEXT("UseButtonActive"));

	FItemInstance InventoryItem = this->Sheriff->InventoryComponent->InventoryItems.InventoryItems[InventoryIndex];

	FDataItem* ItemRow = this->ItemDataTable->FindRow<FDataItem>(InventoryItem.ItemID.RowName, TEXT(""));
	if (!ItemRow) return;

	if (ItemRow->ItemType == EItemType::Consumable)
	{
		EConsumableItemType ConsumableType = EConsumableItemType::None;
		switch (ItemRow->ConsumableType)
		{
		case EConsumableItemType::Health:
			ConsumableType = EConsumableItemType::Health;
			break;
		case EConsumableItemType::Hunger:
			ConsumableType = EConsumableItemType::Hunger;
			break;
		case EConsumableItemType::Thirst:
			ConsumableType = EConsumableItemType::Thirst;
			break;
		default:
			break;
		}
		this->Sheriff->InventoryComponent->UseConsumableItem(this->InventoryIndex);
		UE_LOG(LogTemp, Warning, TEXT("UseButtonActive - ConsumableType: %d"), (int32)ConsumableType);
	}
	else if (ItemRow->ItemType == EItemType::Equippable)
	{
		FItemInstance* ArmorItem = nullptr;
		FItemInstance* WeaponItem = nullptr;

		switch (ItemRow->EquippableType)
		{
		case EEquippableItemType::Armor:
			{
				switch (ItemRow->ArmorType)
				{
				case EArmorType::Chest: ArmorItem = &this->Sheriff->InventoryComponent->Chest;
					break;
				case EArmorType::Legs: ArmorItem = &this->Sheriff->InventoryComponent->Legs;
					break;
				case EArmorType::Head: ArmorItem = &this->Sheriff->InventoryComponent->Head;
					break;
				case EArmorType::Hands: ArmorItem = &this->Sheriff->InventoryComponent->Hands;
					break;
				case EArmorType::Foot: ArmorItem = &this->Sheriff->InventoryComponent->Feet;
					break;
				case EArmorType::Shoulder: ArmorItem = &this->Sheriff->InventoryComponent->Shoulder;
					break;
				default: break;
				}
			}
			break;
		case EEquippableItemType::Weapon:
			{
				switch (ItemRow->WeaponType)
				{
				case EWeaponType::Melee: WeaponItem = &this->Sheriff->InventoryComponent->Weapon;
					UE_LOG(LogTemp, Warning, TEXT("Equipped WeaponType: Melee"));
					break;
				case EWeaponType::Ranged: WeaponItem = &this->Sheriff->InventoryComponent->Weapon;
					break;
				default: break;
				}
			}
			break;
		default:
			break;
		}

		if (ItemRow->ItemType == EItemType::Equippable && ItemRow->EquippableType == EEquippableItemType::Armor)
		{
			if (ArmorItem->Quantity != 0)
			{
				FDataItem* ArmorRow = this->ItemDataTable->FindRow<FDataItem>(ArmorItem->ItemID.RowName, TEXT(""));
				if (!ArmorRow) return;
			}

			this->Sheriff->InventoryComponent->HandleInventoryToArmor(InventoryItem, *ArmorItem, this->InventoryIndex);
		}
		else if (ItemRow->ItemType == EItemType::Equippable && ItemRow->EquippableType == EEquippableItemType::Weapon)
		{
			this->Sheriff->InventoryComponent->HandleInventoryToWeapon(*WeaponItem, this->InventoryIndex);
			UE_LOG(LogTemp, Warning, TEXT("InventoryIndex: %d"), this->InventoryIndex);
		}
	}
	this->RemoveWidget();
}


void UActionMenu::DropButtonActive()
{
	this->Sheriff->InventoryComponent->DropItem(this->InventoryIndex);
	this->RemoveWidget();
}

void UActionMenu::CancelButtonActive()
{
	this->RemoveWidget();
}

void UActionMenu::RemoveWidget()
{
	if (IsInViewport())
	{
		RemoveFromParent();
	}
}