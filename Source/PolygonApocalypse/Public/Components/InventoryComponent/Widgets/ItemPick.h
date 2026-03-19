// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Items/Item/Structs/ItemInstance.h"
#include "ItemPick.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class POLYGONAPOCALYPSE_API UItemPick : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativePreConstruct() override;	
	virtual void NativeOnInitialized() override;

	UPROPERTY()
	FItemInstance ItemInstance;

	UFUNCTION(BlueprintCallable)
	void SetTexts();
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ItemNameText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* QuantityText;

private:
	 UPROPERTY()
	UDataTable* ItemDataTable;
	
	void LoadItemDataTable();
};
