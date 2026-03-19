// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Widgets/Inventory/DragDrop/DragDropWidget.h"

#include "Components/Image.h"
#include "Items/Item/Structs/DataItem.h"

void UDragDropWidget::NativeConstruct()
{
	Super::NativeConstruct();
	this->ItemDataTable = LoadObject<UDataTable>(
		nullptr, TEXT("/Game/PolygonApocalypse/Items/DataTables/DT_DataItem.DT_DataItem"));
	if (!IsValid(this->ItemDataTable))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load DataTable: DT_DataItem"));
	}

	FDataItem* ItemRow = this->ItemDataTable->FindRow<FDataItem>(this->ItemInstance.ItemID.RowName, TEXT(""));
	if (!ItemRow)
		return;

	this->ItemImage->SetBrushFromTexture(ItemRow->Icon);
}
