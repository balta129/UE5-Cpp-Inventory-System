// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryPage.generated.h"

class AItem;
class UCanvasPanel;
enum class EWeaponType : uint8;
enum class EArmorType : uint8;
enum class EItemSlotType : uint8;
struct FItemInstance;
class UVerticalBox;
class UTextBlock;
class UOverlay;
class ASheriff;
class UItemSlot;
class UWrapBox;
/**
 * 
 */
UCLASS()
class POLYGONAPOCALYPSE_API UInventoryPage : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativePreConstruct() override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
							  UDragDropOperation* InOperation) override;

	void StopInformationFadeAnimation();

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* CanvasPanel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	TSubclassOf<AItem> ItemClass;
	
	UFUNCTION(BlueprintCallable)
	void InitializeOwner();

	UPROPERTY(meta = (BindWidget))
	UWrapBox* InventoryWrapBox;

	UPROPERTY(EditAnywhere, Category = "Inventory")
	TSubclassOf<UItemSlot> ItemSlotClass;

	UFUNCTION(BlueprintCallable)
	void UpdateItemSlots();

	void CreateInventorySlots();
	void UpdateEquipSlots();
	void UpdateEquipSlot(UItemSlot& ItemSlot, FItemInstance& ItemInstance, EItemSlotType SlotType, EArmorType ArmorType, EWeaponType WeaponType);
	// === HIDE ===
	UFUNCTION(BlueprintCallable)
	void HideInventoryPage();

	UFUNCTION(BlueprintCallable)
	void ShowInventoryPage();
	
	UPROPERTY(meta = (BindWidget))
	UOverlay* InventoryPageOverlay;
	
	UPROPERTY(meta = (BindWidget))
	UWrapBox* ArmorSlotWrapBox;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Weapon;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Head;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Chest; 

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Legs; 
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Shoulder; 
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Hands; 
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* Feet; 

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* InformationVerticalBox;

	// === EQUIP SLOTS ===
	UPROPERTY(meta = (BindWidget))
	UItemSlot* WeaponSlot;

	UPROPERTY(meta = (BindWidget))
	UItemSlot* ChestSlot;

	UPROPERTY(meta = (BindWidget))
	UItemSlot* LegsSlot;

	UPROPERTY(meta = (BindWidget))
	UItemSlot* HeadSlot;

	UPROPERTY(meta = (BindWidget))
	UItemSlot* FeetSlot;

	UPROPERTY(meta = (BindWidget))
	UItemSlot* HandsSlot;

	UPROPERTY(meta = (BindWidget))
	UItemSlot* ShoulderSlot;

private:
	UPROPERTY()
	ASheriff* Sheriff;

	FTimerHandle InitializeTimer;

	UPROPERTY()
	UDataTable* ItemDataTable;
};
