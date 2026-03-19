// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Widgets/Inventory/ItemSlot/ItemInformation/ItemInformation.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Items/Item/Structs/DataItem.h"

void UItemInformation::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	this->LoadDataTable();
}

void UItemInformation::LoadDataTable()
{
	this->ItemDataTable = LoadObject<UDataTable>(
		nullptr, TEXT("/Game/PolygonApocalypse/Items/DataTables/DT_DataItem.DT_DataItem"));
	if (!IsValid(this->ItemDataTable))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load DataTable: DT_DataItem"));
	}
}

void UItemInformation::Setup(FItemInstance InItemInstance)
{
	
	this->ItemDataTable = LoadObject<UDataTable>(
		nullptr, TEXT("/Game/PolygonApocalypse/Items/DataTables/DT_DataItem.DT_DataItem"));
	if (!IsValid(this->ItemDataTable))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load DataTable: DT_DataItem"));
	}
	
	FDataItem* ItemRow = this->ItemDataTable->FindRow<FDataItem>(InItemInstance.ItemID.RowName, TEXT(""));
	if (!ItemRow) return;

	this->ItemName->SetText(ItemRow->ItemName);
	this->ItemImage->SetBrushFromTexture(ItemRow->Icon);
	this->ItemDescription->SetText(ItemRow->Description);
	if (ItemRow->ItemType == EItemType::Consumable)
	{
		this->EffectValue->SetText(FText::FromString(FString::SanitizeFloat(ItemRow->EffectValue)));
	}
	else
	{
		this->EffectValue->SetText(FText::FromString(FString::SanitizeFloat(ItemRow->Power)));
	}
}
