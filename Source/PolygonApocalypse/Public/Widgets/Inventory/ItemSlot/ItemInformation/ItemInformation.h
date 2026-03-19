// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Items/Item/Structs/ItemInstance.h"
#include "ItemInformation.generated.h"

class UImage;
class UTextBlock;
/**
 * 
 */
UCLASS()
class POLYGONAPOCALYPSE_API UItemInformation : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeOnInitialized() override;
	
	UPROPERTY(EditAnywhere, Category = "Inventory")
	FItemInstance ItemInstance;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ItemName;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ItemDescription;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* EffectValue;

	UPROPERTY(meta = (BindWidget))
	UImage* ItemImage;

	UFUNCTION(BlueprintCallable)
	void Setup(FItemInstance InItemInstance);

private:
	UPROPERTY()
	UDataTable* ItemDataTable;

	void LoadDataTable();
};
