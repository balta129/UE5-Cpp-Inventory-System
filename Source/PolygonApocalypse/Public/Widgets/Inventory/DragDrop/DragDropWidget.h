// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Items/Item/Structs/ItemInstance.h"
#include "DragDropWidget.generated.h"

class UImage;
/**
 * 
 */
UCLASS()
class POLYGONAPOCALYPSE_API UDragDropWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;
	
	 UPROPERTY(EditAnywhere, Category = "Inventory")
	FItemInstance ItemInstance;

	UPROPERTY(meta = (BindWidget))
	UImage* ItemImage;

	UPROPERTY()
	UDataTable* ItemDataTable;
};
