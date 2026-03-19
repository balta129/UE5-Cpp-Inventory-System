// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Components/InventoryComponent/Widgets/ItemPick.h"

#include "Components/TextBlock.h"
#include "Items/Item/Structs/DataItem.h"

void UItemPick::NativePreConstruct()
{
	Super::NativePreConstruct();

}

void UItemPick::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	this->LoadItemDataTable();
	this->SetTexts();
}

void UItemPick::SetTexts()
{
	FDataItem* ItemRow = this->ItemDataTable->FindRow<FDataItem>(this->ItemInstance.ItemID.RowName, TEXT(""));
	if (!ItemRow) return;

	this->ItemNameText->SetText(ItemRow->ItemName);
	this->QuantityText->SetText(FText::AsNumber(this->ItemInstance.Quantity));
}

void UItemPick::LoadItemDataTable()
{
	this->ItemDataTable = LoadObject<UDataTable>(
		nullptr, TEXT("/Game/PolygonApocalypse/Items/DataTables/DT_DataItem.DT_DataItem"));
	if (!IsValid(this->ItemDataTable))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load DataTable: DT_DataItem"));
	}
}
