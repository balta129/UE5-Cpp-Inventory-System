// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Structs/InventoryItems.h"
#include "Widgets/InventoryFullWarning.h"
#include "InventoryComponent.generated.h"

class UItemDrop;
class UItemPick;
class UInventoryFullWarning;
enum class EWeaponType : uint8;
enum class EItemSlotType : uint8;
class UInventoryPage;
enum class EEquippableItemType : uint8;
enum class EArmorType : uint8;
struct FDataItem;
enum class EConsumableItemType : uint8;
class UW_InventoryPage;
enum class EItemType : uint8;
class UW_HUD;
class ASheriff;
class APlayerController;
class AItem;

UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class POLYGONAPOCALYPSE_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	// === INVENTORY ITEMS ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryItems")
	FInventoryItems InventoryItems;

	// === WEAPON ITEM ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WeaponItem")
	FItemInstance Weapon;
	
	// === ARMOR ITEMS ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ArmorItems")
	FItemInstance Chest;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ArmorItems")
	FItemInstance Legs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ArmorItems")
	FItemInstance Head;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ArmorItems")
	FItemInstance Feet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ArmorItems")
	FItemInstance Hands;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ArmorItems")
	FItemInstance Shoulder;

	// === INVENTORY WIDGETS ===
	UFUNCTION(BlueprintCallable)
	void CreateInventoryPage();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidgets")
	TSubclassOf<UInventoryPage> InventoryPageClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidgets")
	UInventoryPage* InventoryPage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidgets")
	USoundWave* PickUpSound;

	// === SET INVENTORY SLOT SIZE ===
	UFUNCTION(BlueprintCallable)
	void SetInventorySlotSize(int32 InSlotSize);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 InventorySlotSize;

	// === USE CONSUMABLE ===
	UFUNCTION(BlueprintCallable)
	void UseConsumableItem(int32 Index);

	// === SWAP ITEMS ===
	void SwapItems(FItemInstance& DraggedItem, FItemInstance& DroppedItem, int32 DraggedItemIndex,
	               int32 DroppedItemIndex, EItemSlotType DraggedItemSlotType,
	               EItemSlotType DroppedItemSlotType, EArmorType DraggedSlotArmorType, EArmorType DroppedSlotArmorType,
	               EWeaponType DraggedSlotWeaponType, EWeaponType DroppedSlotWeaponType);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	USoundWave* EquipSound;

	void HandleInventoryToInventory(FItemInstance& DraggedItem, FItemInstance& DroppedItem, int32 DraggedItemIndex, int32 DroppedItemIndex, FDataItem* DraggedItemRow);
	void HandleInventoryToArmor(FItemInstance& InventoryItem, FItemInstance& ArmorItem, int32 DraggedItemIndex);
	void HandleArmorToInventory(FItemInstance& ArmorItem, FItemInstance InventoryItem, int32 DroppedItemIndex, bool bInInventoryItemSlotEmpty);
	void HandleInventoryToWeapon(FItemInstance& WeaponItem, int32 DraggedItemIndex);
	void HandleWeaponToInventory(FItemInstance& DraggedItem, int32 DroppedItemIndex, FItemInstance& WeaponItem);

	// === DROP ITEM ===
	void DropItem(int32 Index);

protected:
	virtual void BeginPlay() override;

	// === GETTERS ===
	// === GET CONSUMABLE TYPE ===
	static EConsumableItemType GetConsumableType(const FDataItem& InDataItem);

	// === GET EQUIPPABLE TYPE ===
	static EEquippableItemType GetEquippableType(const FDataItem& InDataItem);

	// === GET ARMOR TYPE ===
	static EArmorType GetArmorType(const FDataItem& InDataItem);
	
	// === INVENTORY FULL WARNING WIDGET ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	TSubclassOf<UInventoryFullWarning> InventoryFullWarningWidgetClass;
	
	UPROPERTY()
	UInventoryFullWarning* InventoryFullWarningWidget;
	
	void CreateInventoryFullWarningWidget();
	UFUNCTION(BlueprintCallable)
	void HideInventory();
	UFUNCTION(BlueprintCallable)
	void ShowInventory();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	bool InventoryIsOpen = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidgets")
	USoundWave* InventorySound;

	// === ITEM PICK/DROP INFORMATION WIDGETS===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidgets")
	TSubclassOf<UItemPick> ItemPickedWidgetClass;

	UPROPERTY()
	UItemPick* ItemPicked;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "InventoryWidgets")
	TSubclassOf<UItemDrop> ItemDropWidgetClass;

	UPROPERTY()
	UItemDrop* ItemDrop;

private:
	// === TOGGLE INVENTORY ===
	UFUNCTION(BlueprintCallable)
	void ToggleInventory();

	UPROPERTY()
	bool bIsInventoryOpen = false;
	
	// === PICK ITEM ===
	UFUNCTION(BlueprintCallable)
	void PickItem();

	// === TRACE FOR ITEM ===
	UFUNCTION(BlueprintCallable)
	void TraceForItem(AActor*& Item);

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	float TraceDistance;

	UPROPERTY()
	AActor* ThisItem;

	UPROPERTY()
	AActor* LastItem;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TEnumAsByte<ECollisionChannel> ItemTraceChannel;

	// === OWNER ====
	void InitializeOwner();

	UPROPERTY()
	ASheriff* Sheriff;

	UPROPERTY()
	APlayerController* PlayerController;

	UPROPERTY()
	UDataTable* ItemDataTable;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	USoundWave* EatingSound;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	USoundWave* DrinkingSound;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	USoundWave* HealingSound;

	UPROPERTY(EditAnywhere, Category = "Action Menu")
	TSubclassOf<AItem> ItemClass;
};
