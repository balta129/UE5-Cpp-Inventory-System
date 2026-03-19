// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Items/Item/Structs/ItemInstance.h"
#include "ActionMenu.generated.h"

class UItemPick;
class AItem;
class ASheriff;
class UButton;
/**
 * 
 */
UCLASS()
class POLYGONAPOCALYPSE_API UActionMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativePreConstruct() override;
	virtual void NativeOnInitialized() override;
	
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	
	UPROPERTY(EditAnywhere, Category = "Action Menu")
	int32 InventoryIndex;

	UPROPERTY(EditAnywhere, Category = "Action Menu")
	FItemInstance ItemInstance;
	
	// === BUTTONS ===
	UPROPERTY(meta = (BindWidget))
	UButton* UseButton;

	UPROPERTY(meta = (BindWidget))
	UButton* DropButton;

	UPROPERTY(meta = (BindWidget))
	UButton* CancelButton;

	// === BUTTON FUNCTIONS ===
	UFUNCTION()
	void UseButtonActive();

	UFUNCTION()
	void DropButtonActive();

	UFUNCTION()
	void CancelButtonActive();

private:
	UPROPERTY()
	UDataTable* ItemDataTable;

	void LoadItemDataTable();

	UPROPERTY()
	ASheriff* Sheriff;

	void InitializeOwner();
	void RemoveWidget();
};
