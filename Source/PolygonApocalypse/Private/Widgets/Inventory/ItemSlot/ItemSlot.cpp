// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Widgets/Inventory/ItemSlot/ItemSlot.h"

#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/Image.h"
#include "Components/Overlay.h"
#include "Components/TextBlock.h"
#include "Components/InventoryComponent/InventoryComponent.h"
#include "Items/Item/Structs/DataItem.h"
#include "Kismet/GameplayStatics.h"
#include "Sheriff/Sheriff.h"
#include "Widgets/Inventory/DragDrop/DragDropWidget.h"
#include "Widgets/Inventory/DragDrop/InventoryDragDropOperation.h"
#include "Widgets/Inventory/InventoryPage/InventoryPage.h"
#include "Widgets/Inventory/ItemSlot/ItemSlotType.h"
#include "Widgets/Inventory/ItemSlot/ItemInformation/ItemInformation.h"
#include "Widgets/Inventory/ItemSlot/ActionMenu/ActionMenu.h"

void UItemSlot::NativePreConstruct()
{
	this->LoadItemDataTable();
	this->InitializeSlot();
}

void UItemSlot::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	this->InitializeOwner();
}

FReply UItemSlot::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton))
	{
		return UWidgetBlueprintLibrary::DetectDragIfPressed(InMouseEvent, this, EKeys::LeftMouseButton).NativeReply;
	}

	if (InMouseEvent.IsMouseButtonDown(EKeys::RightMouseButton))
	{
		if (this->SlotType != EItemSlotType::Inventory) return FReply::Handled();
		if (this->ItemInstance.Quantity == 0) return FReply::Handled();

		this->ActionMenu = CreateWidget<UActionMenu>(this, this->ActionMenuWidgetClass);
		this->ActionMenu->InventoryIndex = this->Index;
		this->ActionMenu->ItemInstance = this->ItemInstance;

		FVector2D MousePosition;
		FVector2D Offset(-10.f, -10.f);
		GetWorld()->GetFirstPlayerController()->GetMousePosition(MousePosition.X, MousePosition.Y);

		this->ActionMenu->SetPositionInViewport(MousePosition + Offset);
		this->ActionMenu->AddToViewport();
		return FReply::Handled();
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UItemSlot::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent,
                                     UDragDropOperation*& OutOperation)
{
	UE_LOG(LogTemp, Log, TEXT("Drag detected"));
	if (this->ItemInstance.Quantity == 0) return;

	UInventoryDragDropOperation* DragDropOperation = NewObject<UInventoryDragDropOperation>();
	DragDropOperation->ItemInstance = this->ItemInstance;
	DragDropOperation->Index = this->Index;
	DragDropOperation->SlotType = this->SlotType;
	DragDropOperation->ArmorType = this->ArmorType;
	DragDropOperation->WeaponType = this->WeaponType;

	UE_LOG(LogTemp, Error,
	       TEXT("DragDropOperation details: ItemInstance: %s, Index: %d, SlotType: %d, ArmorType: %d, WeaponType: %d"),
	       *DragDropOperation->ItemInstance.ItemID.RowName.ToString(),
	       DragDropOperation->Index,
	       (int32)DragDropOperation->SlotType,
	       (int32)DragDropOperation->ArmorType,
	       (int32)DragDropOperation->WeaponType);


	UDragDropWidget* DragDropWidget = CreateWidget<UDragDropWidget>(this, DragDropWidgetClass);
	DragDropWidget->ItemInstance = DragDropOperation->ItemInstance;

	DragDropOperation->DefaultDragVisual = DragDropWidget;
	OutOperation = DragDropOperation;
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Started information fade animation and processing drop."));
	this->StartInformationFadeAnimation(this->ItemInstance);
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);
}

bool UItemSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                             UDragDropOperation* InOperation)
{
    UInventoryDragDropOperation* DragDropOperation = Cast<UInventoryDragDropOperation>(InOperation);
    if (!DragDropOperation)
    {
        return false; 
    }

    this->StopInformationFadeAnimation();
    if (this->Sheriff && this->Sheriff->InventoryComponent && this->Sheriff->InventoryComponent->InventoryPage)
    {
        this->Sheriff->InventoryComponent->InventoryPage->StopInformationFadeAnimation();
    }

    UE_LOG(LogTemp, Verbose,
        TEXT("ItemSlot::OnDrop - From(Index:%d, SlotType:%d) -> To(Index:%d, SlotType:%d)"),
        DragDropOperation->Index, (int32)DragDropOperation->SlotType,
        this->Index, (int32)this->SlotType);

    if (DragDropOperation->Index == this->Index && DragDropOperation->SlotType == this->SlotType)
    {
        return true;
    }

    if (this->Sheriff && this->Sheriff->InventoryComponent)
    {
        this->Sheriff->InventoryComponent->SwapItems(
            DragDropOperation->ItemInstance, this->ItemInstance,
            DragDropOperation->Index, this->Index,
            DragDropOperation->SlotType, this->SlotType,
            DragDropOperation->ArmorType, this->ArmorType,
            DragDropOperation->WeaponType, this->WeaponType
        );
    }
	this->StopInformationFadeAnimation();
    return true;
}


void UItemSlot::NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragCancelled(InDragDropEvent, InOperation);
	this->StopInformationFadeAnimation();
	this->Sheriff->InventoryComponent->InventoryPage->StopInformationFadeAnimation();
	
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Orange, TEXT("Drag cancelled, fade animation stopped."));
}

void UItemSlot::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
	if (this->ItemInstance.Quantity == 0) return;

	this->bIsMouseOverSlot = true;

	GetWorld()->GetTimerManager().ClearTimer(TooltipTimerHandle);

	GetWorld()->GetTimerManager().SetTimer(TooltipTimerHandle, [this]()
	{
		if (!this->bIsMouseOverSlot) return;

		if (this->ItemInformation)
		{
			this->ItemInformation->RemoveFromParent();
			this->ItemInformation = nullptr;
		}

		this->ItemInformation = CreateWidget<UItemInformation>(this, this->ItemInformationWidgetClass);
		this->ItemInformation->Setup(this->ItemInstance);
		this->ItemInformation->AddToViewport();

		FVector2D MousePosition;
		GetWorld()->GetFirstPlayerController()->GetMousePosition(MousePosition.X, MousePosition.Y);

		this->ItemInformation->SetPositionInViewport(MousePosition + FVector2D(15.f, 15.f));
	}, 0.05f, false);
}


void UItemSlot::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	this->bIsMouseOverSlot = false;

	GetWorld()->GetTimerManager().ClearTimer(TooltipTimerHandle);

	if (this->ItemInformation)
	{
		this->ItemInformation->RemoveFromParent();
		this->ItemInformation = nullptr;
	}
}

void UItemSlot::NativeDestruct()
{
	GetWorld()->GetTimerManager().ClearTimer(TooltipTimerHandle);
	if (this->ActionMenu)
	{
		this->ActionMenu->RemoveFromParent();
		this->ActionMenu = nullptr;
	}
	if (this->ItemInformation)
	{
		this->ItemInformation->RemoveFromParent();
		this->ItemInformation = nullptr;
	}
	this->StopInformationFadeAnimation();
	Super::NativeDestruct();
}

void UItemSlot::InitializeSlot()
{
	if (this->ItemInstance.ItemID.RowName.IsNone())
	{
		this->ItemOverlay->SetVisibility(ESlateVisibility::Collapsed);
		this->ItemQuantityOverlay->SetVisibility(ESlateVisibility::Collapsed);

		this->ItemImage->SetBrushFromTexture(nullptr);
		this->ItemQuantity->SetText(FText::GetEmpty());
		return;
	}

	FDataItem* ItemRow = this->ItemDataTable->FindRow<FDataItem>(this->ItemInstance.ItemID.RowName, TEXT(""));
	if (!ItemRow)
		return;

	this->ItemImage->SetBrushFromTexture(ItemRow->Icon);
	this->ItemQuantity->SetText(FText::AsNumber(ItemInstance.Quantity));

	this->SetItemVisibility();
}

void UItemSlot::StartInformationFadeAnimation(FItemInstance DraggedItem)
{
	FDataItem* ItemRow = this->ItemDataTable->FindRow<FDataItem>(DraggedItem.ItemID.RowName, TEXT(""));
	if (!ItemRow) return;

	if (this->SlotType != EItemSlotType::Inventory) return;

	switch (ItemRow->EquippableType)
	{
	case EEquippableItemType::Armor:
		{
			switch (ItemRow->ArmorType)
			{
			case EArmorType::Chest:
				{
					this->Sheriff->InventoryComponent->InventoryPage->ChestSlot->PlayFadeAnimation();
					break;
				}
			case EArmorType::Legs:
				{
					this->Sheriff->InventoryComponent->InventoryPage->LegsSlot->PlayFadeAnimation();
					break;
				}
			case EArmorType::Head:
				{
					this->Sheriff->InventoryComponent->InventoryPage->HeadSlot->PlayFadeAnimation();
					break;
				}
			case EArmorType::Hands:
				{
					this->Sheriff->InventoryComponent->InventoryPage->HandsSlot->PlayFadeAnimation();
					break;
				}
			case EArmorType::Foot:
				{
					this->Sheriff->InventoryComponent->InventoryPage->FeetSlot->PlayFadeAnimation();
					break;
				}
			case EArmorType::Shoulder:
				{
					this->Sheriff->InventoryComponent->InventoryPage->ShoulderSlot->PlayFadeAnimation();
					break;
				}
			default:
				break;
			}
		}
	case EEquippableItemType::Weapon:
		{
			switch (ItemRow->WeaponType)
			{
			case EWeaponType::Melee:
				{
					this->Sheriff->InventoryComponent->InventoryPage->WeaponSlot->PlayFadeAnimation();
					break;
				}
			case EWeaponType::Ranged:
				{
					this->Sheriff->InventoryComponent->InventoryPage->WeaponSlot->PlayFadeAnimation();
					break;
				}
			default:
				break;
			}
		}
	default:
		break;
	}
}

void UItemSlot::PlayFadeAnimation()
{
	PlayAnimation(this->FadeAnimation, 0.f, 10000000, EUMGSequencePlayMode::Forward);
}

void UItemSlot::StopInformationFadeAnimation()
{
	this->Sheriff->InventoryComponent->InventoryPage->ChestSlot->StopAnimation(this->FadeAnimation);
	this->Sheriff->InventoryComponent->InventoryPage->LegsSlot->StopAnimation(this->FadeAnimation);
	this->Sheriff->InventoryComponent->InventoryPage->HeadSlot->StopAnimation(this->FadeAnimation);
	this->Sheriff->InventoryComponent->InventoryPage->HandsSlot->StopAnimation(this->FadeAnimation);
	this->Sheriff->InventoryComponent->InventoryPage->FeetSlot->StopAnimation(this->FadeAnimation);
	this->Sheriff->InventoryComponent->InventoryPage->ShoulderSlot->StopAnimation(this->FadeAnimation);
	this->Sheriff->InventoryComponent->InventoryPage->WeaponSlot->StopAnimation(this->FadeAnimation);
}

void UItemSlot::LoadItemDataTable()
{
	this->ItemDataTable = LoadObject<UDataTable>(
		nullptr, TEXT("/Game/PolygonApocalypse/Items/DataTables/DT_DataItem.DT_DataItem"));
	if (!IsValid(this->ItemDataTable))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load DataTable: DT_DataItem"));
	}
}

void UItemSlot::InitializeOwner()
{
	this->Sheriff = Cast<ASheriff>(UGameplayStatics::GetPlayerController(this, 0)->GetPawn());
}

void UItemSlot::SetItemVisibility()
{
	if (this->ItemInstance.Quantity <= 0)
	{
		this->ItemOverlay->SetVisibility(ESlateVisibility::Collapsed);
	}
	else if (this->ItemInstance.Quantity == 1)
	{
		this->ItemOverlay->SetVisibility(ESlateVisibility::Visible);
		this->ItemQuantityOverlay->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		this->ItemOverlay->SetVisibility(ESlateVisibility::Visible);
		this->ItemQuantityOverlay->SetVisibility(ESlateVisibility::Visible);
	}
}
