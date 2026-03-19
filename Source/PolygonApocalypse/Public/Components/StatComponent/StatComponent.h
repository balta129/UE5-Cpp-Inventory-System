// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Sheriff/Sheriff.h"
#include "StatComponent.generated.h"

UENUM(BlueprintType)
enum class ESlowdownLevel : uint8
{
	None UMETA(DisplayName = "None"),
	Slight UMETA(DisplayName = "Slight"),
	Moderate UMETA(DisplayName = "Moderate"),
	Heavy UMETA(DisplayName = "Heavy"),
	Maximum UMETA(DisplayName = "Maximum")
};

UCLASS(Blueprintable, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class POLYGONAPOCALYPSE_API UStatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UStatComponent();
	void HandleInitialize();
	
protected:
	virtual void BeginPlay() override;
	void HandleAutoIncreases();

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	// === CROUCH ===
	UPROPERTY()
	bool bIsCrouching = false;

	UFUNCTION(BlueprintCallable)
	void HandleCrouching(bool isCrouching);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crouch")
	float CrouchingWalkSpeed = 200.0f;
	// === DAMAGE ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	float WeaponDamage = 20.f;

	UFUNCTION(BlueprintCallable)
	void IncreaseDamage(float InDamage);

	UFUNCTION(BlueprintCallable)
	void DecreaseDamage(float InDamage);

	// === HEALTH ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float CurrentHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth;

	UFUNCTION(BlueprintCallable)
	void UpgradeMaxHealth(float InValue);

	UFUNCTION(BlueprintCallable)
	void IncreaseHealth(float InValue);

	UFUNCTION(BlueprintCallable)
	void DecreaseHealth(float InValue);

	UFUNCTION(BlueprintCallable)
	void OnHealthChange();

	// === THIRST ===
	UPROPERTY()
	ESlowdownLevel ThirstSlowdownLevel = ESlowdownLevel::None;

	UPROPERTY()
	float ThirstDeltaTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thirst")
	float CurrentThirst;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thirst")
	float MaxThirst;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thirst")
	float ThirstIncreaseAmount = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thirst")
	float ThirstThreshold_Slight = 70.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thirst")
	float ThirstThreshold_Moderate = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thirst")
	float ThirstThreshold_Heavy = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thirst")
	float ThirstThreshold_Maximum = 100.0f;

	UPROPERTY()
	bool bIsThirsty = false;
	
	UFUNCTION(BlueprintCallable)
	void IncreaseThirst(float InValue);

	UFUNCTION(BlueprintCallable)
	void DecreaseThirst(float InValue);

	UFUNCTION(BlueprintCallable)
	void HandleThirstSlowdown(ESlowdownLevel InThirstSlowdownLevel);

	UFUNCTION(BlueprintCallable)
	void OnThirstChange();

	UFUNCTION(BlueprintCallable)
	void UpdateThirstState();

	// === HUNGER ===
	UPROPERTY()
	ESlowdownLevel HungerSlowdownLevel = ESlowdownLevel::None;

	UPROPERTY()
	float HungerDeltaTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunger")
	float CurrentHunger;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunger")
	float MaxHunger;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunger")
	float HungerIncreaseAmount = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunger")
	float HungerThreshold_Slight = 70.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunger")
	float HungerThreshold_Moderate = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunger")
	float HungerThreshold_Heavy = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunger")
	float HungerThreshold_Maximum = 100.0f;

	UPROPERTY()
	bool bIsHungry = false;
	
	UFUNCTION(BlueprintCallable)
	void IncreaseHunger(float InValue);

	UFUNCTION(BlueprintCallable)
	void DecreaseHunger(float InValue);

	UFUNCTION(BlueprintCallable)
	void HandleHungerSlowdown(ESlowdownLevel InHungerSlowdownLevel);

	UFUNCTION(BlueprintCallable)
	void OnHungerChange();

	UFUNCTION(BlueprintCallable)
	void UpdateHungerState();

	// === STAMINA ===
	UPROPERTY()
	float StaminaDeltaTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	bool bIsStaminaEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float CurrentStamina;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float MaxStamina;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float StaminaIncreaseAmount = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float StaminaDecreaseAmount = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float ReUsableStaminaPercent = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float SprintSpeedMultiplier = 1.5f;

	UFUNCTION(BlueprintCallable)
	void UpgradeMaxStamina(float InValue);

	UFUNCTION(BlueprintCallable)
	void IncreaseStamina(float InValue);

	UFUNCTION(BlueprintCallable)
	void DecreaseStamina(float InValue);

	UFUNCTION(BlueprintCallable)
	void OnStaminaChange();

	UFUNCTION(BlueprintCallable)
	void Sprint();

	UFUNCTION(BlueprintCallable)
	void StopSprint();

	// === DEFENCE ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Defence")
	float Defence = 0.0f;

	UPROPERTY()
	float DefencePercentage = 0.0f;

	UFUNCTION(BlueprintCallable)
	void IncreaseDefence(float InDefence);

	UFUNCTION(BlueprintCallable)
	void DecreaseDefence(float InDefence);

	UFUNCTION(BlueprintCallable)
	void UpdateDefencePercentage();

	// === GET DAMAGE ===
	UFUNCTION(BlueprintCallable)
	void GetDamage(float InDamage);
	
	// === CAMERA SIGHT ON LOW CONDITION (HUNGRY OR THIRSTY) ===
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vignette")
	UMaterial* VignetteMaterial;
	
	UPROPERTY()
	UMaterialInstanceDynamic* VignetteMaterialInstance;
	
	UPROPERTY()
	FName Density = "Density";
	
	UPROPERTY()
	float DensityValue = 5.0f;

	UFUNCTION(BlueprintCallable)
	void UpdateVignetteEffect(float DeltaTime);

private:
	UPROPERTY()
	ASheriff* Sheriff;

	UPROPERTY()
	float BaseMovementSpeed = 0.0f;

	// === HUNGER & THIRST UPDATE MOVEMENT SPEED ===
	void UpdateMovementSpeed();
	float CalculateThirstSlowMultiplier(ESlowdownLevel InThirstSlowdownLevel);
	float CalculateHungerSlowMultiplier(ESlowdownLevel InHungerSlowdownLevel);

	UPROPERTY()
	float IncreaseInterval = 0.1f;

	UPROPERTY()
	float TotalDeltaTime = 0.0f;
};
