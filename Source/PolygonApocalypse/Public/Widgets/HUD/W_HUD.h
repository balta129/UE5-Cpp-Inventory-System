// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "W_HUD.generated.h"

/**
 * 
 */
UCLASS()
class POLYGONAPOCALYPSE_API UW_HUD : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable)
	void UpdateBars();
	
	// === HEALTH BAR ===
	UPROPERTY(meta = (BindWidget))
	UProgressBar* HealthBar;
	
	UFUNCTION(BlueprintCallable)
	void UpdateHealthBar(float InCurrentHealth, float InMaxHealth);

	// === THIRST BAR ===
	UPROPERTY(meta = (BindWidget))
	UProgressBar* ThirstBar;

	UFUNCTION(BlueprintCallable)
	void UpdateThirstBar(float InCurrentThirst, float InMaxThirst);

	// === HUNGER BAR ===
	UPROPERTY(meta = (BindWidget))
	UProgressBar* HungerBar;

	UFUNCTION(BlueprintCallable)
	void UpdateHungerBar(float InCurrentHunger, float InMaxHunger);

	// === STAMINA BAR ===
	UPROPERTY(meta = (BindWidget))
	UProgressBar* StaminaBar;

	UFUNCTION(BlueprintCallable)
	void UpdateStaminaBar(float InCurrentStamina, float InMaxStamina);

	// === PICK UP MESSAGE ===

	UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
	void ShowPickupMessage(const FString& Message);

	UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
	void HidePickupMessage();

private:
	UPROPERTY()
	class ASheriff* Sheriff;
};
