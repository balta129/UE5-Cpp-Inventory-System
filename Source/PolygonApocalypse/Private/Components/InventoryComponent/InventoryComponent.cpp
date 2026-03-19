#include "Components/InventoryComponent/InventoryComponent.h"

#include "Chaos/Convex.h"
#include "Components/HUDComponent/HUDComponent.h"
#include "Components/StatComponent/StatComponent.h"
#include "Items/Components/HighlatableComponent/I_Highlatable.h"
#include "Items/Components/PickupMessageComponent/PickupMessageComponent.h"
#include "Items/Item/Item.h"
#include "Widgets/Inventory/InventoryPage/InventoryPage.h"
#include "Items/Item/Structs/DataItem.h"
#include "Kismet/GameplayStatics.h"
#include "Sheriff/Sheriff.h"
#include "Widgets/Inventory/ItemSlot/ItemSlotType.h"
#include "Components/InventoryComponent/Widgets/InventoryFullWarning.h"
#include "Components/InventoryComponent/Widgets/ItemPick.h"
#include "Components/InventoryComponent/Widgets/ItemDrop.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	this->TraceDistance = 1000.0f;
}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
	this->InitializeOwner();
	this->SetInventorySlotSize(this->InventorySlotSize);
	this->CreateInventoryPage();
}

void UInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                        FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	AActor* OutItem;
	this->TraceForItem(OutItem);
}

void UInventoryComponent::CreateInventoryPage()
{
	this->InventoryPage = CreateWidget<UInventoryPage>(this->PlayerController, this->InventoryPageClass);
	this->InventoryPage->AddToViewport();
	this->InventoryPage->HideInventoryPage();
}

void UInventoryComponent::InitializeOwner()
{
	this->Sheriff = Cast<ASheriff>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	this->PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	this->ItemDataTable = LoadObject<UDataTable>(
		nullptr, TEXT("/Game/PolygonApocalypse/Items/DataTables/DT_DataItem.DT_DataItem"));
	if (!IsValid(this->ItemDataTable))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load DataTable: DT_DataItem"));
	}
}

void UInventoryComponent::SetInventorySlotSize(int32 InSlotSize)
{
	this->InventoryItems.InventoryItems.SetNum(InSlotSize);
}


void UInventoryComponent::UseConsumableItem(int32 Index)
{
	FItemInstance& ConsumableItem = this->InventoryItems.InventoryItems[Index];
	FDataItem* ConsumableItemRow = this->ItemDataTable->FindRow<FDataItem>(ConsumableItem.ItemID.RowName, TEXT(""));
	if (!ConsumableItemRow) return;

	switch (ConsumableItemRow->ConsumableType)
	{
	case EConsumableItemType::Health:
		{
			this->Sheriff->StatComponent->IncreaseHealth(ConsumableItemRow->EffectValue);
			ConsumableItem.Quantity -= 1;
			if (ConsumableItem.Quantity <= 0)
			{
				ConsumableItem = FItemInstance();
			}

			UGameplayStatics::PlaySoundAtLocation(this, this->HealingSound, GetOwner()->GetActorLocation());
		}
		break;
	case EConsumableItemType::Hunger:
		{
			this->Sheriff->StatComponent->DecreaseHunger(ConsumableItemRow->EffectValue);
			ConsumableItem.Quantity -= 1;
			if (ConsumableItem.Quantity <= 0)
			{
				ConsumableItem = FItemInstance();
			}
			UGameplayStatics::PlaySoundAtLocation(this, this->EatingSound, GetOwner()->GetActorLocation());
		}
		break;
	case EConsumableItemType::Thirst:
		{
			this->Sheriff->StatComponent->DecreaseThirst(ConsumableItemRow->EffectValue);
			ConsumableItem.Quantity -= 1;
			if (ConsumableItem.Quantity <= 0)
			{
				ConsumableItem = FItemInstance();
			}
			UGameplayStatics::PlaySoundAtLocation(this, this->DrinkingSound, GetOwner()->GetActorLocation());
		}
		break;
	default: break;
	}
	this->InventoryPage->UpdateItemSlots();
}

void UInventoryComponent::SwapItems(FItemInstance& DraggedItem, FItemInstance& DroppedItem, int32 DraggedItemIndex,
                                    int32 DroppedItemIndex, EItemSlotType DraggedItemSlotType,
                                    EItemSlotType DroppedItemSlotType, EArmorType DraggedSlotArmorType,
                                    EArmorType DroppedSlotArmorType,
                                    EWeaponType DraggedSlotWeaponType, EWeaponType DroppedSlotWeaponType)
{
	UE_LOG(LogTemp, Log, TEXT("SWAP REQUESTED"));
	FDataItem* DraggedItemRow = this->ItemDataTable->FindRow<FDataItem>(DraggedItem.ItemID.RowName, TEXT(""));
	if (!DraggedItemRow)
		return;

	bool bCanSwap = false;

	if (DraggedItemSlotType == EItemSlotType::Inventory && DroppedItemSlotType == EItemSlotType::Inventory)
	{
		bCanSwap = true;
		UE_LOG(LogTemp, Warning, TEXT("Inventory to Inventory, DraggedItemSlotType: %d, DroppedItemSlotType: %d"),
		       static_cast<int32>(DraggedItemSlotType), static_cast<int32>(DroppedItemSlotType));
	}

	else if (DraggedItemSlotType == EItemSlotType::Inventory && DroppedItemSlotType == EItemSlotType::Armor)
	{
		if (DraggedItemRow->ItemType == EItemType::Equippable)
		{
			if (DraggedItemRow->ArmorType == DroppedSlotArmorType)
			{
				bCanSwap = true;
				UE_LOG(LogTemp, Warning, TEXT("Inventory to Armor, DraggedItemSlotType: %d, DroppedItemSlotType: %d"),
				       static_cast<int32>(DraggedItemSlotType), static_cast<int32>(DroppedItemSlotType));
			}
		}
	}

	else if (DraggedItemSlotType == EItemSlotType::Armor && DroppedItemSlotType == EItemSlotType::Inventory)
	{
		if (this->InventoryItems.InventoryItems[DroppedItemIndex].Quantity == 0)
		{
			bCanSwap = true;
		}
		else
		{
			FDataItem* DroppedItemRow = this->ItemDataTable->FindRow<FDataItem>(
				this->InventoryItems.InventoryItems[DroppedItemIndex].ItemID.RowName, TEXT(""));
			if (!DroppedItemRow) return;

			if (DroppedItemRow->ItemType == EItemType::Equippable)
			{
				if (DroppedItemRow->ArmorType == DraggedSlotArmorType)
				{
					bCanSwap = true;
				}
			}
		}
		UE_LOG(LogTemp, Warning, TEXT("Armor to Inventory, DraggedItemSlotType: %d, DroppedItemSlotType: %d"),
		       static_cast<int32>(DraggedItemSlotType), static_cast<int32>(DroppedItemSlotType));
	}

	else if (DraggedItemSlotType == EItemSlotType::Inventory && DroppedItemSlotType == EItemSlotType::Weapon)
	{
		if (DraggedItemRow->ItemType == EItemType::Equippable)
		{
			if (DraggedItemRow->WeaponType == DroppedSlotWeaponType)
			{
				bCanSwap = true;
				UE_LOG(LogTemp, Warning, TEXT("Inventory to Weapon, DraggedItemSlotType: %d, DroppedItemSlotType: %d"),
				       static_cast<int32>(DraggedItemSlotType), static_cast<int32>(DroppedItemSlotType));
			}
		}
	}

	else if (DraggedItemSlotType == EItemSlotType::Weapon && DroppedItemSlotType == EItemSlotType::Inventory)
	{
		bCanSwap = true;
		UE_LOG(LogTemp, Warning, TEXT("Weapon to Inventory, DraggedItemSlotType: %d, DroppedItemSlotType: %d"),
		       static_cast<int32>(DraggedItemSlotType), static_cast<int32>(DroppedItemSlotType));
	}


	if (!bCanSwap)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid drag-drop combination: %d -> %d"),
		       (int32)DraggedItemSlotType, (int32)DroppedItemSlotType);
		return;
	}

	if (DraggedItemSlotType == EItemSlotType::Inventory && DroppedItemSlotType == EItemSlotType::Inventory)
	{
		this->HandleInventoryToInventory(DraggedItem, DroppedItem, DraggedItemIndex, DroppedItemIndex, DraggedItemRow);

		UE_LOG(LogTemp, Warning, TEXT("InventorySlot to InventorySlot swap requested"))
		this->InventoryPage->UpdateItemSlots();
	}

	else if (DraggedItemSlotType == EItemSlotType::Inventory && DroppedItemSlotType == EItemSlotType::Armor)
	{
		FItemInstance InventoryItem = InventoryItems.InventoryItems[DraggedItemIndex];
		FDataItem* InventoryItemRow = this->ItemDataTable->FindRow<FDataItem>(InventoryItem.ItemID.RowName, TEXT(""));
		if (!InventoryItemRow) return;

		UE_LOG(LogTemp, Log, TEXT("ArmorType: %d"), static_cast<int32>(InventoryItemRow->ArmorType));

		FItemInstance* ArmorItem = nullptr;

		switch (InventoryItemRow->ArmorType)
		{
		case EArmorType::Chest:
			{
				ArmorItem = &this->Chest;
				break;
			}
		case EArmorType::Legs:
			{
				ArmorItem = &this->Legs;
				break;
			}
		case EArmorType::Head:
			{
				ArmorItem = &this->Head;
				break;
			}
		case EArmorType::Hands:
			{
				ArmorItem = &this->Hands;
				break;
			}
		case EArmorType::Shoulder:
			{
				ArmorItem = &this->Shoulder;
				break;
			}
		case EArmorType::Foot:
			{
				ArmorItem = &this->Feet;
				break;
			}
		default: break;
		}

		this->HandleInventoryToArmor(InventoryItem, *ArmorItem, DraggedItemIndex);

		UE_LOG(LogTemp, Warning, TEXT("InventorySlot to ArmorSlot swap requested"))
		this->InventoryPage->UpdateItemSlots();
	}

	else if (DraggedItemSlotType == EItemSlotType::Armor && DroppedItemSlotType == EItemSlotType::Inventory)
	{
		FItemInstance InventoryItem = this->InventoryItems.InventoryItems[DroppedItemIndex];
		bool bInventoryItemSlotEmpty = false;

		if (this->InventoryItems.InventoryItems[DroppedItemIndex].Quantity == 0) bInventoryItemSlotEmpty = true;
		FItemInstance* ArmorItem = nullptr;

		switch (DraggedSlotArmorType)
		{
		case EArmorType::Chest:
			{
				ArmorItem = &this->Chest;
				break;
			}
		case EArmorType::Legs:
			{
				ArmorItem = &this->Legs;
				break;
			}
		case EArmorType::Head:
			{
				ArmorItem = &this->Head;
				break;
			}
		case EArmorType::Hands:
			{
				ArmorItem = &this->Hands;
				break;
			}
		case EArmorType::Shoulder:
			{
				ArmorItem = &this->Shoulder;
				break;
			}
		case EArmorType::Foot:
			{
				ArmorItem = &this->Feet;
				break;
			}
		default: break;
		}

		if (ArmorItem)
		{
			this->HandleArmorToInventory(*ArmorItem, InventoryItem, DroppedItemIndex, bInventoryItemSlotEmpty);
		}
		UE_LOG(LogTemp, Warning, TEXT("ArmorSlot to InventorySlot swap requested"))
	}

	else if (DraggedItemSlotType == EItemSlotType::Inventory && DroppedItemSlotType == EItemSlotType::Weapon)
	{
		if (DraggedItemRow->EquippableType == EEquippableItemType::Weapon)
		{
			this->HandleInventoryToWeapon(this->Weapon, DraggedItemIndex);
		}
	}

	else if (DraggedItemSlotType == EItemSlotType::Weapon && DroppedItemSlotType == EItemSlotType::Inventory)
	{
		this->HandleWeaponToInventory(DraggedItem, DroppedItemIndex, this->Weapon);
	}

	this->InventoryPage->UpdateItemSlots();
}

void UInventoryComponent::HandleInventoryToInventory(FItemInstance& DraggedItem, FItemInstance& DroppedItem,
                                                     int32 DraggedItemIndex, int32 DroppedItemIndex,
                                                     FDataItem* DraggedItemRow)
{
	if (DraggedItemIndex == DroppedItemIndex) return;
	
	int32 RemainingStack = DraggedItem.Quantity;
	int32 MaxStackSize = DraggedItemRow->MaxStackSize;
	if (DraggedItemRow->bStackable)
	{
		if (DraggedItem.ItemID.RowName == DroppedItem.ItemID.RowName)
		{
			int32 Space = MaxStackSize - DroppedItem.Quantity;
			if (Space > 0)
			{
				int32 ToAdd = FMath::Min(RemainingStack, Space);
				this->InventoryItems.InventoryItems[DroppedItemIndex].Quantity += ToAdd;
				RemainingStack -= ToAdd;
				this->InventoryItems.InventoryItems[DraggedItemIndex].Quantity = RemainingStack;
				if (RemainingStack <= 0)
				{
					this->InventoryItems.InventoryItems[DraggedItemIndex] = FItemInstance();
				}
				UGameplayStatics::PlaySoundAtLocation(this, this->EquipSound, GetOwner()->GetActorLocation());
			}
			else
			{
				this->InventoryItems.InventoryItems[DraggedItemIndex] = DraggedItem;
				this->InventoryItems.InventoryItems[DroppedItemIndex] = DroppedItem;
				UGameplayStatics::PlaySoundAtLocation(this, this->EquipSound, GetOwner()->GetActorLocation());
			}
		}
		else
		{
			this->InventoryItems.InventoryItems[DraggedItemIndex] = DroppedItem;
			this->InventoryItems.InventoryItems[DroppedItemIndex] = DraggedItem;
			UGameplayStatics::PlaySoundAtLocation(this, this->EquipSound, GetOwner()->GetActorLocation());
		}
		this->InventoryPage->UpdateItemSlots();
		return;
	}

	this->InventoryItems.InventoryItems[DraggedItemIndex] = DroppedItem;
	this->InventoryItems.InventoryItems[DroppedItemIndex] = DraggedItem;
	UGameplayStatics::PlaySoundAtLocation(this, this->EquipSound, GetOwner()->GetActorLocation());
	this->InventoryPage->UpdateItemSlots();
}

void UInventoryComponent::HandleInventoryToArmor(FItemInstance& InventoryItem, FItemInstance& ArmorItem,
                                                 int32 DraggedItemIndex)
{
	FDataItem* InventoryItemRow = this->ItemDataTable->FindRow<FDataItem>(InventoryItem.ItemID.RowName, TEXT(""));
	if (!InventoryItemRow) return;

	if (ArmorItem.Quantity != 0)
	{
		FDataItem* ArmorItemRow = this->ItemDataTable->FindRow<FDataItem>(ArmorItem.ItemID.RowName, TEXT(""));
		if (!ArmorItemRow) return;

		this->Sheriff->StatComponent->DecreaseDefence(ArmorItemRow->Power);
	}
	this->InventoryItems.InventoryItems[DraggedItemIndex] = ArmorItem;
	ArmorItem = InventoryItem;
	this->Sheriff->StatComponent->IncreaseDefence(InventoryItemRow->Power);
	UGameplayStatics::PlaySoundAtLocation(this, this->EquipSound, GetOwner()->GetActorLocation());
	this->InventoryPage->UpdateItemSlots();
}

void UInventoryComponent::HandleArmorToInventory(FItemInstance& ArmorItem, FItemInstance InventoryItem,
                                                 int32 DroppedItemIndex, bool bInInventoryItemSlotEmpty)
{
	this->InventoryItems.InventoryItems[DroppedItemIndex] = ArmorItem;
	FDataItem* ArmorItemRow = this->ItemDataTable->FindRow<FDataItem>(ArmorItem.ItemID.RowName, TEXT(""));
	if (!ArmorItemRow) return;

	this->Sheriff->StatComponent->DecreaseDefence(ArmorItemRow->Power);
	ArmorItem = InventoryItem;
	if (!bInInventoryItemSlotEmpty)
	{
		FDataItem* InventoryItemRow = this->ItemDataTable->FindRow<FDataItem>(
			InventoryItem.ItemID.RowName, TEXT(""));
		if (!InventoryItemRow) return;
		this->Sheriff->StatComponent->IncreaseDefence(InventoryItemRow->Power);
	}
	UGameplayStatics::PlaySoundAtLocation(this, this->EquipSound, GetOwner()->GetActorLocation());
	this->InventoryPage->UpdateItemSlots();
}

void UInventoryComponent::HandleInventoryToWeapon(FItemInstance& WeaponItem, int32 DraggedItemIndex)
{
	FItemInstance TempItem = FItemInstance();
	if (WeaponItem.Quantity != 0)
	{
		TempItem = WeaponItem;
		FDataItem* WeaponItemRow = this->ItemDataTable->FindRow<FDataItem>(WeaponItem.ItemID.RowName, TEXT(""));
		if (WeaponItemRow)
		{
			this->Sheriff->StatComponent->DecreaseDamage(WeaponItemRow->Power);
		}
	}

	FItemInstance& InventoryItem = this->InventoryItems.InventoryItems[DraggedItemIndex];
	FDataItem* InventoryItemRow = this->ItemDataTable->FindRow<FDataItem>(InventoryItem.ItemID.RowName, TEXT(""));
	if (!InventoryItemRow) return;

	WeaponItem = InventoryItem;
	this->Sheriff->StatComponent->IncreaseDamage(InventoryItemRow->Power);

	InventoryItem = TempItem;
	this->Sheriff->ChangeWeapon(WeaponItem);
	UE_LOG(LogTemp, Warning, TEXT("WeaponItem changed to: %s"), *WeaponItem.ItemID.RowName.ToString());
	UGameplayStatics::PlaySoundAtLocation(this, this->EquipSound, GetOwner()->GetActorLocation());
	this->InventoryPage->UpdateItemSlots();
}


void UInventoryComponent::HandleWeaponToInventory(FItemInstance& DraggedItem, int32 DroppedItemIndex,
                                                  FItemInstance& WeaponItem)
{
	FDataItem* DraggedItemRow = this->ItemDataTable->FindRow<FDataItem>(DraggedItem.ItemID.RowName, TEXT(""));
	if (!DraggedItemRow) return;

	if (this->InventoryItems.InventoryItems[DroppedItemIndex].Quantity == 0)
	{
		this->InventoryItems.InventoryItems[DroppedItemIndex] = DraggedItem;
		WeaponItem = FItemInstance();
		this->Sheriff->StatComponent->DecreaseDamage(DraggedItemRow->Power);
		this->Sheriff->ChangeWeapon(WeaponItem);
		UGameplayStatics::PlaySoundAtLocation(this, this->EquipSound, GetOwner()->GetActorLocation());
	}
	else
	{
		FDataItem* DroppedItemRow = this->ItemDataTable->FindRow<FDataItem>(
			this->InventoryItems.InventoryItems[DroppedItemIndex].ItemID.RowName, TEXT(""));
		if (!DroppedItemRow) return;

		if (DroppedItemRow->EquippableType == EEquippableItemType::Weapon)
		{
			FItemInstance TempItem = this->InventoryItems.InventoryItems[DroppedItemIndex];
			this->InventoryItems.InventoryItems[DroppedItemIndex] = WeaponItem;
			this->Sheriff->StatComponent->DecreaseDamage(DraggedItemRow->Power);
			WeaponItem = TempItem;
			this->Sheriff->StatComponent->IncreaseDamage(DroppedItemRow->Power);
			this->Sheriff->ChangeWeapon(WeaponItem);
			UGameplayStatics::PlaySoundAtLocation(this, this->EquipSound, GetOwner()->GetActorLocation());
		}
	}
	this->InventoryPage->UpdateItemSlots();
}

void UInventoryComponent::DropItem(int32 Index)
{
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	FVector SpawnLocation = this->Sheriff->GetActorLocation() + this->Sheriff->GetActorForwardVector() * 100.f;
	FRotator SpawnRotation = FRotator::ZeroRotator;

	AItem* SpawnedItem = GetWorld()->SpawnActor<AItem>(this->ItemClass, SpawnLocation, SpawnRotation, SpawnParams);
	SpawnedItem->ItemInstance = this->Sheriff->InventoryComponent->InventoryItems.InventoryItems[Index];
	SpawnedItem->UpdateItemVisual();

	if (this->ItemDrop && this->ItemDrop->IsInViewport())
	{
		this->ItemDrop->RemoveFromParent();
	}
	this->ItemDrop = CreateWidget<UItemDrop>(this->PlayerController, this->ItemDropWidgetClass);
	this->ItemDrop->ItemInstance = this->Sheriff->InventoryComponent->InventoryItems.InventoryItems[Index];
	this->ItemDrop->SetTexts();
	this->ItemDrop->AddToViewport();

	this->Sheriff->InventoryComponent->InventoryItems.InventoryItems[Index] = FItemInstance();
	UGameplayStatics::PlaySoundAtLocation(this, this->PickUpSound, GetOwner()->GetActorLocation());
	this->Sheriff->InventoryComponent->InventoryPage->UpdateItemSlots();
}

EConsumableItemType UInventoryComponent::GetConsumableType(const FDataItem& InDataItem)
{
	switch (InDataItem.ConsumableType)
	{
	case EConsumableItemType::Health:
		return EConsumableItemType::Health;
	case EConsumableItemType::Hunger:
		return EConsumableItemType::Hunger;
	case EConsumableItemType::Thirst:
		return EConsumableItemType::Thirst;
	default:
		return EConsumableItemType::None;
	}
}

EEquippableItemType UInventoryComponent::GetEquippableType(const FDataItem& InDataItem)
{
	switch (InDataItem.EquippableType)
	{
	case EEquippableItemType::Weapon:
		return EEquippableItemType::Weapon;
	case EEquippableItemType::Armor:
		return EEquippableItemType::Armor;
	default:
		return EEquippableItemType::None;
	}
}

EArmorType UInventoryComponent::GetArmorType(const FDataItem& InDataItem)
{
	switch (InDataItem.ArmorType)
	{
	case EArmorType::Chest:
		return EArmorType::Chest;
	case EArmorType::Legs:
		return EArmorType::Legs;
	case EArmorType::Head:
		return EArmorType::Head;
	case EArmorType::Hands:
		return EArmorType::Hands;
	case EArmorType::Foot:
		return EArmorType::Foot;
	case EArmorType::Shoulder:
		return EArmorType::Shoulder;
	default:
		return EArmorType::None;
	}
}

void UInventoryComponent::CreateInventoryFullWarningWidget()
{
	this->InventoryFullWarningWidget = CreateWidget<UInventoryFullWarning>(
		this->PlayerController, this->InventoryFullWarningWidgetClass);

	this->InventoryFullWarningWidget->AddToViewport();
}

void UInventoryComponent::HideInventory()
{
	if (!this->InventoryIsOpen) return;

	this->InventoryIsOpen = false;
	FInputModeGameOnly InputMode;
	this->PlayerController->SetInputMode(InputMode);
	this->PlayerController->SetShowMouseCursor(false);
	this->InventoryPage->HideInventoryPage();
	this->bIsInventoryOpen = false;
	UGameplayStatics::PlaySoundAtLocation(this, this->InventorySound, GetOwner()->GetActorLocation());
}

void UInventoryComponent::ShowInventory()
{
	this->InventoryIsOpen = true;
	FInputModeGameAndUI InputMode;
	this->PlayerController->SetInputMode(InputMode);
	this->PlayerController->SetShowMouseCursor(true);
	this->InventoryPage->ShowInventoryPage();
	this->bIsInventoryOpen = true;
	UGameplayStatics::PlaySoundAtLocation(this, this->InventorySound, GetOwner()->GetActorLocation());
}

void UInventoryComponent::ToggleInventory()
{
	if (this->bIsInventoryOpen)
	{
		this->HideInventory();
	}
	else
	{
		this->ShowInventory();
	}
}

void UInventoryComponent::PickItem()
{
	int32 TotalPickedAmount = 0;
	AActor* PickedItem = nullptr;
	this->TraceForItem(PickedItem);
	if (!IsValid(PickedItem)) return;

	AItem* Item = Cast<AItem>(PickedItem);
	if (Item->ItemInstance.Quantity <= 0) return;

	FDataItem* ItemRow = this->ItemDataTable->FindRow<FDataItem>(Item->ItemInstance.ItemID.RowName, TEXT(""));
	if (!ItemRow) return;

	int32 RemainingStack = Item->ItemInstance.Quantity;
	int32 MaxStackSize = ItemRow->MaxStackSize;

	if (ItemRow->bStackable)
	{
		for (FItemInstance& InventoryItem : this->InventoryItems.InventoryItems)
		{
			if (RemainingStack <= 0)
			{
				Item->Destroy();
				break;
			}

			if (Item->ItemInstance.ItemID.RowName == InventoryItem.ItemID.RowName)
			{
				int32 Space = MaxStackSize - InventoryItem.Quantity;
				if (Space > 0)
				{
					int32 ToAdd = FMath::Min(RemainingStack, Space);
					InventoryItem.Quantity += ToAdd;
					RemainingStack -= ToAdd;
					Item->ItemInstance.Quantity -= ToAdd;
					TotalPickedAmount += ToAdd;
				}
			}
		}
	}

	for (FItemInstance& InventoryItem : this->InventoryItems.InventoryItems)
	{
		if (RemainingStack <= 0)
			break;

		if (InventoryItem.Quantity <= 0)
		{
			InventoryItem = Item->ItemInstance;
			InventoryItem.Quantity = RemainingStack;

			TotalPickedAmount += RemainingStack;
			RemainingStack = 0;

			Item->Destroy();
			break;
		}
	}

	if (TotalPickedAmount > 0)
	{
		if (this->ItemPicked && this->ItemPicked->IsInViewport())
		{
			this->ItemPicked->RemoveFromParent();
		}
		this->ItemPicked = CreateWidget<UItemPick>(this->PlayerController, this->ItemPickedWidgetClass);
		if (this->ItemPicked)
		{
			FItemInstance DisplayInstance = Item->ItemInstance;
			DisplayInstance.Quantity = TotalPickedAmount;

			this->ItemPicked->ItemInstance = DisplayInstance;
			this->ItemPicked->SetTexts();
			this->ItemPicked->AddToViewport();
		}

		this->InventoryPage->UpdateItemSlots();
		UGameplayStatics::PlaySoundAtLocation(this, this->PickUpSound, GetOwner()->GetActorLocation());
	}
	else
	{
		if (this->InventoryFullWarningWidget && this->InventoryFullWarningWidget->IsInViewport())
		{
			this->InventoryFullWarningWidget->RemoveFromParent();
		}
		this->CreateInventoryFullWarningWidget();
	}
}

void UInventoryComponent::TraceForItem(AActor*& Item)
{
	Item = this->ThisItem;
	if (!IsValid(GEngine))
		return;
	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	const FVector2D ViewportCenter = ViewportSize / 2.f;
	FVector TraceStart;
	FVector Forward;
	if (!UGameplayStatics::DeprojectScreenToWorld(this->PlayerController, ViewportCenter, TraceStart, Forward))
		return;

	const FVector TraceEnd = TraceStart + Forward * this->TraceDistance;
	FHitResult HitResult;
	GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, this->ItemTraceChannel);

	this->LastItem = this->ThisItem;
	this->ThisItem = HitResult.GetActor();

	if (!IsValid(this->ThisItem))
	{
		if (IsValid(this->Sheriff->HUDComponent->HUDWidgetInstance))
		{
			this->Sheriff->HUDComponent->HUDWidgetInstance->HidePickupMessage();
		}
	}
	if (this->LastItem == this->ThisItem) return;

	if (IsValid(this->ThisItem))
	{
		if (UActorComponent* Highlatable = ThisItem->FindComponentByInterface(UI_Highlatable::StaticClass());
			IsValid(Highlatable))
		{
			II_Highlatable::Execute_Highlight(Highlatable);
		}

		UPickupMessageComponent* PickupMessageComponent = Cast<UPickupMessageComponent>(
			this->ThisItem->FindComponentByClass(UPickupMessageComponent::StaticClass()));
		if (!IsValid(PickupMessageComponent))
		{
			return;
		}

		if (IsValid(this->Sheriff->HUDComponent->HUDWidgetInstance))
		{
			this->Sheriff->HUDComponent->HUDWidgetInstance->
			      ShowPickupMessage(
				      PickupMessageComponent->
				      GetPickupMessage());
		}
	}

	if (IsValid(this->LastItem))
	{
		if (UActorComponent* Highlatable = LastItem->FindComponentByInterface(UI_Highlatable::StaticClass());
			IsValid(Highlatable))
		{
			II_Highlatable::Execute_UnHighlight(Highlatable);
		}
	}
}
