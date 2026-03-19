// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Items/Item/Structs/ItemInstance.h"
#include "ItemSlot.generated.h"

class UActionMenu;
class UItemInformation;
enum class EEquippableItemType : uint8;
enum class EWeaponType : uint8;
enum class EArmorType : uint8;
enum class EItemSlotType : uint8;
class UDragDropWidget;
class ASheriff;
class UTextBlock;
class UImage;
class UOverlay;
/**
 * 
 */
UCLASS()
class POLYGONAPOCALYPSE_API UItemSlot : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativePreConstruct() override;
	virtual void NativeOnInitialized() override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
	                                  UDragDropOperation*& OutOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
	                          UDragDropOperation* InOperation) override;
	
	virtual void NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnMouseLeave(const FPointerEvent& InMouseEvent) override;
	virtual void NativeDestruct() override;
	
	void LoadItemDataTable();
	void InitializeOwner();
	void SetItemVisibility();

	UFUNCTION(BlueprintCallable)
	void InitializeSlot();

	UPROPERTY(EditAnywhere, Transient, meta = (BindWidgetAnim))
	UWidgetAnimation* FadeAnimation;

	UFUNCTION(BlueprintCallable)
	void StartInformationFadeAnimation(FItemInstance DraggedItem);

	void PlayFadeAnimation();

	UPROPERTY()
	UItemSlot* AnimatedSlot;

	UFUNCTION(BlueprintCallable)
	void StopInformationFadeAnimation();

	UPROPERTY(meta = (BindWidget))
	UImage* ItemImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ItemQuantity;

	UPROPERTY(meta = (BindWidget))
	UOverlay* ItemOverlay;

	UPROPERTY(meta = (BindWidget))
	UOverlay* ItemQuantityOverlay;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FItemInstance ItemInstance;

	UPROPERTY(EditAnywhere, Category = "Item")
	int32 Index;

	UPROPERTY(EditAnywhere, Category = "Item")
	EItemSlotType SlotType;

	UPROPERTY(EditAnywhere, Category = "Item")
	EArmorType ArmorType;

	UPROPERTY(EditAnywhere, Category = "Item")
	EWeaponType WeaponType;

	UPROPERTY(EditAnywhere, Category = "Item")
	TSubclassOf<UDragDropWidget> DragDropWidgetClass;

	UPROPERTY(EditAnywhere, Category = "Item")
	TSubclassOf<UItemInformation> ItemInformationWidgetClass;

	UPROPERTY(EditAnywhere, Category = "Item")
	TSubclassOf<UActionMenu> ActionMenuWidgetClass;

	UPROPERTY()
	UActionMenu* ActionMenu;

	UPROPERTY()
	UItemInformation* ItemInformation;

private:
	UPROPERTY()
	UDataTable* ItemDataTable;

	UPROPERTY()
	ASheriff* Sheriff;

	FTimerHandle TooltipTimerHandle;
	
	bool bIsMouseOverSlot = false;
};
