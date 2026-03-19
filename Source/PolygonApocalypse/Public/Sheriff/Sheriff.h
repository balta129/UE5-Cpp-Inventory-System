// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Sheriff.generated.h"

struct FItemInstance;

UCLASS()
class POLYGONAPOCALYPSE_API ASheriff : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASheriff();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sheriff")
	bool bIsCrouching = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sheriff")
	bool bIsConditionLow = false;

	// === CHECK IF CAN JUMP ===
	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool CanPerformJump();

	// === CHANGE WEAPON ===
	UFUNCTION(BlueprintCallable)
	void ChangeWeapon(FItemInstance WeaponItem);
	
	// === COMPONENTS ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	UStaticMeshComponent* WeaponStaticMeshComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStatComponent* StatComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UHUDComponent* HUDComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UInventoryComponent* InventoryComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UCameraComponent* CameraComponent;

private:
	UPROPERTY()
	UDataTable* ItemDataTable;

	void LoadDataTable();
};
