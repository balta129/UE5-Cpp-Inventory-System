// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#include "Components/StatComponent/StatComponent.h"

#include "Camera/CameraComponent.h"
#include "Components/HUDComponent/HUDComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Math/UnitConversion.h"
#include "Sheriff/Sheriff.h"

UStatComponent::UStatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UStatComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UStatComponent::HandleInitialize()
{
	this->Sheriff = Cast<ASheriff>(GetOwner());
	this->BaseMovementSpeed = this->Sheriff->GetCharacterMovement()->MaxWalkSpeed;
	this->UpdateDefencePercentage();
	this->VignetteMaterialInstance = UMaterialInstanceDynamic::Create(VignetteMaterial, this);

	this->Sheriff->CameraComponent->PostProcessSettings.WeightedBlendables.Array.Add(
		FWeightedBlendable(1.0f, this->VignetteMaterialInstance));
	this->Sheriff->HUDComponent->HUDWidgetInstance->UpdateBars();
}

void UStatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	this->TotalDeltaTime += DeltaTime;
	if (this->TotalDeltaTime >= this->IncreaseInterval)
	{
		this->HandleAutoIncreases();
	}
	this->UpdateVignetteEffect(DeltaTime);
}

void UStatComponent::HandleAutoIncreases()
{
	this->IncreaseHunger(this->HungerIncreaseAmount);
	this->IncreaseThirst(this->ThirstIncreaseAmount);
	this->IncreaseStamina(this->StaminaIncreaseAmount);
	this->TotalDeltaTime = 0.0f;
}

void UStatComponent::HandleCrouching(bool bInIsCrouching)
{
	this->bIsCrouching = bInIsCrouching;
	this->Sheriff->bIsCrouching = this->bIsCrouching;
	if (this->bIsCrouching)
	{
		this->Sheriff->GetCharacterMovement()->MaxWalkSpeed = this->CrouchingWalkSpeed;
		this->UpdateMovementSpeed();
		return;
	}
	this->UpdateMovementSpeed();
}

void UStatComponent::IncreaseDamage(float InDamage)
{
	this->WeaponDamage += InDamage;
}

void UStatComponent::DecreaseDamage(float InDamage)
{
	this->WeaponDamage -= InDamage;
}

// === HEALTH ===
void UStatComponent::UpgradeMaxHealth(float InValue)
{
	this->MaxHealth += InValue;
	this->OnHealthChange();
}

void UStatComponent::IncreaseHealth(float InValue)
{
	this->CurrentHealth += InValue;
	if (this->CurrentHealth > this->MaxHealth)
	{
		this->CurrentHealth = this->MaxHealth;
	}
	this->OnHealthChange();
}

void UStatComponent::DecreaseHealth(float InValue)
{
	this->CurrentHealth -= InValue;
	if (this->CurrentHealth < 0.0f)
	{
		this->CurrentHealth = 0.0f;
		// DIE
	}
	this->OnHealthChange();
}

void UStatComponent::OnHealthChange()
{
	this->Sheriff->HUDComponent->HUDWidgetInstance->UpdateHealthBar(this->CurrentHealth, this->MaxHealth);
}

// === THIRST ===
void UStatComponent::IncreaseThirst(float InValue)
{
	this->CurrentThirst += InValue;
	if (this->CurrentThirst > this->MaxThirst)
	{
		this->CurrentThirst = this->MaxThirst;
	}
	this->UpdateThirstState();
}

void UStatComponent::DecreaseThirst(float InValue)
{
	UE_LOG(LogTemp, Warning, TEXT("Decrease Thirst"));
	this->CurrentThirst -= InValue;
	if (this->CurrentThirst < 0.0f)
	{
		this->CurrentThirst = 0.0f;
	}
	this->UpdateThirstState();
}

void UStatComponent::UpdateThirstState()
{
	this->OnThirstChange();
	float ThirstPercent = (this->CurrentThirst / this->MaxThirst) * 100.0f;

	if (ThirstPercent >= this->ThirstThreshold_Maximum)
	{
		this->ThirstSlowdownLevel = ESlowdownLevel::Maximum;
		this->bIsThirsty = true;
	}
	else if (ThirstPercent >= this->ThirstThreshold_Heavy)
	{
		this->ThirstSlowdownLevel = ESlowdownLevel::Heavy;
		this->bIsThirsty = true;
	}
	else if (ThirstPercent >= this->ThirstThreshold_Moderate)
	{
		this->ThirstSlowdownLevel = ESlowdownLevel::Moderate;
		this->bIsThirsty = false;
	}
	else if (ThirstPercent >= this->ThirstThreshold_Slight)
	{
		this->ThirstSlowdownLevel = ESlowdownLevel::Slight;
		this->bIsThirsty = false;
	}
	else
	{
		this->ThirstSlowdownLevel = ESlowdownLevel::None;
		this->bIsThirsty = false;
	}
	this->HandleThirstSlowdown(this->ThirstSlowdownLevel);
	this->UpdateVignetteEffect(GetWorld()->DeltaTimeSeconds);
}

void UStatComponent::HandleThirstSlowdown(ESlowdownLevel InThirstSlowdownLevel)
{
	this->ThirstSlowdownLevel = InThirstSlowdownLevel;
	UpdateMovementSpeed();
}

float UStatComponent::CalculateThirstSlowMultiplier(ESlowdownLevel InThirstSlowdownLevel)
{
	switch (InThirstSlowdownLevel)
	{
	case ESlowdownLevel::Maximum: return 0.2f;
	case ESlowdownLevel::Heavy: return 0.4f;
	case ESlowdownLevel::Moderate: return 0.6f;
	case ESlowdownLevel::Slight: return 0.8f;
	default: return 1.0f;
	}
}

void UStatComponent::OnThirstChange()
{
	this->Sheriff->HUDComponent->HUDWidgetInstance->UpdateThirstBar(this->CurrentThirst, this->MaxThirst);
}

// === HUNGER ===
void UStatComponent::UpdateHungerState()
{
	this->OnHungerChange();

	float HungerPercent = (this->CurrentHunger / this->MaxHunger) * 100.0f;

	if (HungerPercent >= this->HungerThreshold_Maximum)
	{
		this->HungerSlowdownLevel = ESlowdownLevel::Maximum;
		this->bIsHungry = true;
	}
	else if (HungerPercent >= this->HungerThreshold_Heavy)
	{
		this->HungerSlowdownLevel = ESlowdownLevel::Heavy;
		this->bIsHungry = true;
	}
	else if (HungerPercent >= this->HungerThreshold_Moderate)
	{
		this->HungerSlowdownLevel = ESlowdownLevel::Moderate;
		this->bIsHungry = false;
	}
	else if (HungerPercent >= this->HungerThreshold_Slight)
	{
		this->HungerSlowdownLevel = ESlowdownLevel::Slight;
		this->bIsHungry = false;
	}
	else
	{
		this->HungerSlowdownLevel = ESlowdownLevel::None;
		this->bIsHungry = false;
	}
	this->HandleHungerSlowdown(this->HungerSlowdownLevel);
	this->UpdateVignetteEffect(GetWorld()->DeltaTimeSeconds);
}

void UStatComponent::IncreaseHunger(float InValue)
{
	this->CurrentHunger += InValue;
	if (this->CurrentHunger > this->MaxHunger)
	{
		this->CurrentHunger = this->MaxHunger;
	}
	this->UpdateHungerState();
}

void UStatComponent::DecreaseHunger(float InValue)
{
	this->CurrentHunger -= InValue;
	if (this->CurrentHunger < 0.0f)
	{
		this->CurrentHunger = 0.0f;
	}
	this->UpdateHungerState();
}

void UStatComponent::HandleHungerSlowdown(ESlowdownLevel InHungerSlowdownLevel)
{
	this->HungerSlowdownLevel = InHungerSlowdownLevel;
	UpdateMovementSpeed();
}

float UStatComponent::CalculateHungerSlowMultiplier(ESlowdownLevel InHungerSlowdownLevel)
{
	switch (InHungerSlowdownLevel)
	{
	case ESlowdownLevel::Maximum: return 0.2f;
	case ESlowdownLevel::Heavy: return 0.4f;
	case ESlowdownLevel::Moderate: return 0.6f;
	case ESlowdownLevel::Slight: return 0.8f;
	default: return 1.0f;
	}
}

void UStatComponent::OnHungerChange()
{
	this->Sheriff->HUDComponent->HUDWidgetInstance->UpdateHungerBar(this->CurrentHunger, this->MaxHunger);
}

// === UPDATE MOVEMENT SPEED DEPENDS ON SLOWDOWN LEVEL ===
void UStatComponent::UpdateMovementSpeed()
{
	float ThirstMultiplier = CalculateThirstSlowMultiplier(this->ThirstSlowdownLevel);
	float HungerMultiplier = CalculateHungerSlowMultiplier(this->HungerSlowdownLevel);

	float FinalMultiplier = FMath::Min(ThirstMultiplier, HungerMultiplier);

	if (this->Sheriff->bIsCrouching)
	{
		float NewCrouchSpeed = this->CrouchingWalkSpeed * FinalMultiplier;
		this->Sheriff->GetCharacterMovement()->MaxWalkSpeed = NewCrouchSpeed;
		return;
	}
	float NewSpeed = this->BaseMovementSpeed * FinalMultiplier;
	this->Sheriff->GetCharacterMovement()->MaxWalkSpeed = NewSpeed;
}

// === UPDATE VIGNETTE EFFECT DEPENDS ON CONDITION ===
void UStatComponent::UpdateVignetteEffect(float DeltaTime)
{
	float HungerPercent = (this->CurrentHunger / this->MaxHunger);
	float ThirstPercent = (this->CurrentThirst / this->MaxThirst);
	float FinalPercent = FMath::Max(HungerPercent, ThirstPercent);
	float TargetDensity = FMath::Lerp(5.0f, 1.0f, FinalPercent);

	this->DensityValue = FMath::FInterpTo(this->DensityValue, TargetDensity, DeltaTime, 5.0f);
	this->VignetteMaterialInstance->SetScalarParameterValue(this->Density, this->DensityValue);
}

// === STAMINA ===
void UStatComponent::UpgradeMaxStamina(float InValue)
{
	this->MaxStamina += InValue;
	this->OnStaminaChange();
}

void UStatComponent::Sprint()
{
	if (this->bIsHungry == true || this->bIsThirsty == true)
	{
		return;
	}
	if (bIsStaminaEnabled == false || this->Sheriff->bIsCrouching)
		return;
	this->DecreaseStamina(this->StaminaDecreaseAmount);

	if (this->CurrentStamina <= 0.0f)
	{
		this->CurrentStamina = 0.0f;
		this->bIsStaminaEnabled = false;
	}
	this->Sheriff->GetCharacterMovement()->MaxWalkSpeed = this->BaseMovementSpeed * SprintSpeedMultiplier;
}

void UStatComponent::StopSprint()
{
	if (this->bIsHungry == true || this->bIsThirsty == true)
	{
		return;
	}
	float StaminaPercent = (this->CurrentStamina / this->MaxStamina) * 100.0f;
	if (StaminaPercent < this->ReUsableStaminaPercent)
	{
		this->bIsStaminaEnabled = false;
	}
	if (Sheriff->bIsCrouching)
	{
		this->Sheriff->GetCharacterMovement()->MaxWalkSpeed = this->CrouchingWalkSpeed;
		return;
	}
	this->Sheriff->GetCharacterMovement()->MaxWalkSpeed = this->BaseMovementSpeed;
}

void UStatComponent::IncreaseStamina(float InValue)
{
	this->CurrentStamina += InValue;

	if (this->CurrentStamina > this->MaxStamina)
	{
		this->CurrentStamina = this->MaxStamina;
	}
	this->OnStaminaChange();

	float StaminaPercent = (this->CurrentStamina / this->MaxStamina) * 100.0f;

	if (StaminaPercent >= this->ReUsableStaminaPercent)
	{
		this->bIsStaminaEnabled = true;
	}
}

void UStatComponent::DecreaseStamina(float InValue)
{
	this->CurrentStamina -= InValue;
	if (this->CurrentStamina < 0.0f)
	{
		this->CurrentStamina = 0.0f;
	}
	this->OnStaminaChange();
}

void UStatComponent::OnStaminaChange()
{
	this->Sheriff->HUDComponent->HUDWidgetInstance->UpdateStaminaBar(this->CurrentStamina, this->MaxStamina);
}

// === DEFENCE ===
void UStatComponent::IncreaseDefence(float InDefence)
{
	this->Defence += InDefence;
	this->UpdateDefencePercentage();
}

void UStatComponent::DecreaseDefence(float InDefence)
{
	this->Defence -= InDefence;
	this->UpdateDefencePercentage();
}

void UStatComponent::UpdateDefencePercentage()
{
	this->DefencePercentage = this->Defence / (this->Defence + 100.0f);
}

// === GET DAMAGE ===
void UStatComponent::GetDamage(float InDamage)
{
	float Damage = InDamage * (1.0f - this->DefencePercentage);
	this->DecreaseHealth(Damage);
}
