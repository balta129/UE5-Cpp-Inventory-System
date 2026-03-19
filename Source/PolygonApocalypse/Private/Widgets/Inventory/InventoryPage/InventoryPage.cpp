// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Widgets/Inventory/InventoryPage/InventoryPage.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/Overlay.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/WrapBox.h"
#include "Widgets/Inventory/ItemSlot/ItemSlot.h"
#include "Components/InventoryComponent/InventoryComponent.h"
#include "Items/Item/Item.h"
#include "Items/Item/Enums/ArmorType.h"
#include "Items/Item/Enums/WeaponType.h"
#include "Items/Item/Structs/DataItem.h"
#include "Kismet/GameplayStatics.h"
#include "Sheriff/Sheriff.h"
#include "Widgets/Inventory/DragDrop/InventoryDragDropOperation.h"
#include "Widgets/Inventory/ItemSlot/ItemSlotType.h"

class UInventoryDragDropOperation;

void UInventoryPage::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	this->InitializeOwner();
	GetWorld()->GetTimerManager().SetTimer(
		InitializeTimer,
		this,
		&UInventoryPage::UpdateItemSlots,
		0.1f,
		false
	);
}

void UInventoryPage::NativePreConstruct()
{
	Super::NativePreConstruct();
	this->ItemDataTable = LoadObject<UDataTable>(
		nullptr, TEXT("/Game/PolygonApocalypse/Items/DataTables/DT_DataItem.DT_DataItem"));
	if (!IsValid(this->ItemDataTable))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load DataTable: DT_DataItem"));
	}
}

bool UInventoryPage::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                                  UDragDropOperation* InOperation)
{
	UInventoryDragDropOperation* DragDropOperation = Cast<UInventoryDragDropOperation>(InOperation);
	if (!DragDropOperation) return false;

	if (DragDropOperation->SlotType != EItemSlotType::Inventory)
		return false;
	
	if (DragDropOperation->ItemInstance.Quantity == 0)
		return false;

	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Inventory Page OnDrop Activated."));
	
	if (this->Sheriff)
	{
		FVector SpawnLocation = FVector::ZeroVector;
		FRotator SpawnRotation = FRotator::ZeroRotator;
		SpawnLocation = this->Sheriff->GetActorLocation() + (this->Sheriff->GetActorForwardVector() * 200.0f);
		SpawnRotation = this->Sheriff->GetActorRotation();
		AItem* SpawnedItem = GetWorld()->SpawnActor<AItem>(this->ItemClass, SpawnLocation, SpawnRotation);
		SpawnedItem->ItemInstance = DragDropOperation->ItemInstance;
		SpawnedItem->UpdateItemVisual();
		this->Sheriff->InventoryComponent->InventoryItems.InventoryItems[DragDropOperation->Index] = FItemInstance();
		this->StopInformationFadeAnimation();
		this->UpdateItemSlots();
		UGameplayStatics::PlaySoundAtLocation(this,this->Sheriff->InventoryComponent->PickUpSound, this->Sheriff->GetActorLocation());
		return true;
	}
	return Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);
}

void UInventoryPage::StopInformationFadeAnimation()
{
	this->ChestSlot->StopAnimation(this->ChestSlot->FadeAnimation);
	this->LegsSlot->StopAnimation(this->LegsSlot->FadeAnimation);
	this->HeadSlot->StopAnimation(this->HeadSlot->FadeAnimation);
	this->HandsSlot->StopAnimation(this->HandsSlot->FadeAnimation);
	this->FeetSlot->StopAnimation(this->FeetSlot->FadeAnimation);
	this->ShoulderSlot->StopAnimation(this->ShoulderSlot->FadeAnimation);
	this->WeaponSlot->StopAnimation(this->WeaponSlot->FadeAnimation);
}

void UInventoryPage::InitializeOwner()
{
	this->Sheriff = Cast<ASheriff>(UGameplayStatics::GetPlayerController(this, 0)->GetPawn());
}

void UInventoryPage::UpdateItemSlots()
{
	if (!this->Sheriff) return;

	if (UDragDropOperation* ActiveOp = UWidgetBlueprintLibrary::GetDragDroppingContent())
	{
		UWidgetBlueprintLibrary::CancelDragDrop();
	}
	this->CreateInventorySlots();
	this->UpdateEquipSlots();
}

void UInventoryPage::CreateInventorySlots()
{
	this->InventoryWrapBox->ClearChildren();
	for (int i = 0; i < this->Sheriff->InventoryComponent->InventoryItems.InventoryItems.Num(); i++)
	{
		UItemSlot* ItemSlot = CreateWidget<UItemSlot>(this, ItemSlotClass);
		ItemSlot->ItemInstance = this->Sheriff->InventoryComponent->InventoryItems.InventoryItems[i];

		ItemSlot->Index = i;
		ItemSlot->SlotType = EItemSlotType::Inventory;
		if (ItemSlot->ItemInstance.Quantity != 0)
		{
			FDataItem* ItemInstanceRow = this->ItemDataTable->FindRow<FDataItem>(
				ItemSlot->ItemInstance.ItemID.RowName, TEXT(""));
			if (!ItemInstanceRow) return;

			ItemSlot->ArmorType = ItemInstanceRow->ArmorType;
			ItemSlot->WeaponType = ItemInstanceRow->WeaponType;
		}
		else
		{
			ItemSlot->ArmorType = EArmorType::None;
			ItemSlot->WeaponType = EWeaponType::None;
		}
		this->InventoryWrapBox->AddChild(ItemSlot);
	}
}

void UInventoryPage::UpdateEquipSlots()
{
	this->UpdateEquipSlot(*this->WeaponSlot, this->Sheriff->InventoryComponent->Weapon, EItemSlotType::Weapon,
	                      EArmorType::None, EWeaponType::Melee);
	this->UpdateEquipSlot(*this->ChestSlot, this->Sheriff->InventoryComponent->Chest, EItemSlotType::Armor,
	                      EArmorType::Chest, EWeaponType::None);
	this->UpdateEquipSlot(*this->LegsSlot, this->Sheriff->InventoryComponent->Legs, EItemSlotType::Armor,
	                      EArmorType::Legs, EWeaponType::None);
	this->UpdateEquipSlot(*this->HeadSlot, this->Sheriff->InventoryComponent->Head, EItemSlotType::Armor,
	                      EArmorType::Head, EWeaponType::None);
	this->UpdateEquipSlot(*this->FeetSlot, this->Sheriff->InventoryComponent->Feet, EItemSlotType::Armor,
	                      EArmorType::Foot, EWeaponType::None);
	this->UpdateEquipSlot(*this->HandsSlot, this->Sheriff->InventoryComponent->Hands, EItemSlotType::Armor,
	                      EArmorType::Hands, EWeaponType::None);
	this->UpdateEquipSlot(*this->ShoulderSlot, this->Sheriff->InventoryComponent->Shoulder, EItemSlotType::Armor,
	                      EArmorType::Shoulder, EWeaponType::None);
}

void UInventoryPage::UpdateEquipSlot(UItemSlot& ItemSlot, FItemInstance& ItemInstance, EItemSlotType SlotType,
                                     EArmorType ArmorType, EWeaponType WeaponType)
{
	ItemSlot.SlotType = SlotType;
	ItemSlot.ItemInstance = ItemInstance;
	if (ItemSlot.ItemInstance.Quantity != 0)
	{
		FDataItem* ItemRow = this->ItemDataTable->FindRow<FDataItem>(ItemSlot.ItemInstance.ItemID.RowName, TEXT(""));
		if (!ItemRow) return;
		ItemSlot.WeaponType = ItemRow->WeaponType;
		ItemSlot.ArmorType = ItemRow->ArmorType;
	}
	else
	{
		ItemSlot.WeaponType = WeaponType;
		ItemSlot.ArmorType = ArmorType;
	}
	ItemSlot.InitializeSlot();
}

void UInventoryPage::HideInventoryPage()
{
	this->InventoryPageOverlay->SetVisibility(ESlateVisibility::Collapsed);
	this->WeaponSlot->SetVisibility(ESlateVisibility::Collapsed);
	this->ArmorSlotWrapBox->SetVisibility(ESlateVisibility::Collapsed);
	this->Weapon->SetVisibility(ESlateVisibility::Collapsed);
	this->Head->SetVisibility(ESlateVisibility::Collapsed);
	this->Chest->SetVisibility(ESlateVisibility::Collapsed);
	this->Legs->SetVisibility(ESlateVisibility::Collapsed);
	this->Shoulder->SetVisibility(ESlateVisibility::Collapsed);
	this->Hands->SetVisibility(ESlateVisibility::Collapsed);
	this->Feet->SetVisibility(ESlateVisibility::Collapsed);
	this->InformationVerticalBox->SetVisibility(ESlateVisibility::Collapsed);

	if (UDragDropOperation* ActiveOp = UWidgetBlueprintLibrary::GetDragDroppingContent())
	{
		UWidgetBlueprintLibrary::CancelDragDrop();
	}
	this->StopInformationFadeAnimation();
}

void UInventoryPage::ShowInventoryPage()
{
	this->InventoryPageOverlay->SetVisibility(ESlateVisibility::Visible);
	this->WeaponSlot->SetVisibility(ESlateVisibility::Visible);
	this->ArmorSlotWrapBox->SetVisibility(ESlateVisibility::Visible);
	this->Weapon->SetVisibility(ESlateVisibility::Visible);
	this->Head->SetVisibility(ESlateVisibility::Visible);
	this->Chest->SetVisibility(ESlateVisibility::Visible);
	this->Legs->SetVisibility(ESlateVisibility::Visible);
	this->Shoulder->SetVisibility(ESlateVisibility::Visible);
	this->Hands->SetVisibility(ESlateVisibility::Visible);
	this->Feet->SetVisibility(ESlateVisibility::Visible);
	this->InformationVerticalBox->SetVisibility(ESlateVisibility::Visible);
}
