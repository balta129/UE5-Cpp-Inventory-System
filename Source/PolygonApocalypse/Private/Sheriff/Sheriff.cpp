// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Sheriff/Sheriff.h"

#include "Camera/CameraComponent.h"
#include "Components/HUDComponent/HUDComponent.h"
#include "Components/InventoryComponent/InventoryComponent.h"
#include "Components/StatComponent/StatComponent.h"
#include "Items/Item/Structs/DataItem.h"


// Sets default values
ASheriff::ASheriff()
{
	PrimaryActorTick.bCanEverTick = false;

	this->WeaponStaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponStaticMeshComponent"));
	this->WeaponStaticMeshComponent->SetupAttachment(GetMesh(), TEXT("MeleeWeapon"));
	this->WeaponStaticMeshComponent->SetRelativeLocation(FVector::ZeroVector);
	this->WeaponStaticMeshComponent->SetRelativeRotation(FRotator::ZeroRotator);
}

// Called when the game starts or when spawned
void ASheriff::BeginPlay()
{
	Super::BeginPlay();
	this->StatComponent = FindComponentByClass<UStatComponent>();
	this->HUDComponent = FindComponentByClass<UHUDComponent>();
	this->InventoryComponent = FindComponentByClass<UInventoryComponent>();
	this->CameraComponent = FindComponentByClass<UCameraComponent>();
	if (this->StatComponent)
	{
		this->StatComponent->HandleInitialize();
	}
	this->LoadDataTable();
}

// Called every frame
void ASheriff::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool ASheriff::CanPerformJump()
{
	return !this->bIsCrouching && !this->StatComponent->bIsThirsty && !this->StatComponent->bIsHungry;
}

void ASheriff::ChangeWeapon(FItemInstance WeaponItem)
{
	UE_LOG(LogTemp, Warning, TEXT("Change Weapon requested."))
	if (WeaponItem.Quantity <= 0)
	{
		this->WeaponStaticMeshComponent->SetStaticMesh(nullptr);
		UE_LOG(LogTemp, Warning, TEXT("StaticMesh is Null"))
	}
	else
	{
		FDataItem* WeaponItemRow = this->ItemDataTable->FindRow<FDataItem>(WeaponItem.ItemID.RowName, TEXT(""));
		if (!WeaponItemRow) return;

		this->WeaponStaticMeshComponent->SetStaticMesh(WeaponItemRow->StaticMesh);
		UE_LOG(LogTemp, Warning, TEXT("StaticMesh is Changed"))
	}
}

void ASheriff::LoadDataTable()
{
	this->ItemDataTable = LoadObject<UDataTable>(
		nullptr, TEXT("/Game/PolygonApocalypse/Items/DataTables/DT_DataItem.DT_DataItem"));
	if (!IsValid(this->ItemDataTable))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load DataTable: DT_DataItem"));
	}
}
