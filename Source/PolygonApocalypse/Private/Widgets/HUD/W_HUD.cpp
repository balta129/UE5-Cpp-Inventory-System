// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Widgets/HUD/W_HUD.h"

#include "Components/StatComponent/StatComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sheriff/Sheriff.h"

void UW_HUD::NativeConstruct()
{
	Super::NativeConstruct();
	this->Sheriff = Cast<ASheriff>(UGameplayStatics::GetPlayerController(this, 0)->GetPawn());
}

void UW_HUD::UpdateBars()
{
	this->UpdateHealthBar(this->Sheriff->StatComponent->CurrentHealth, this->Sheriff->StatComponent->MaxHealth);
	this->UpdateThirstBar(this->Sheriff->StatComponent->CurrentThirst, this->Sheriff->StatComponent->MaxThirst);
	this->UpdateHungerBar(this->Sheriff->StatComponent->CurrentHunger, this->Sheriff->StatComponent->MaxHunger);
	this->UpdateStaminaBar(this->Sheriff->StatComponent->CurrentStamina, this->Sheriff->StatComponent->MaxStamina);
}

void UW_HUD::UpdateHealthBar(float InCurrentHealth, float InMaxHealth)
{
	this->HealthBar->SetPercent(InCurrentHealth / InMaxHealth);
}

void UW_HUD::UpdateThirstBar(float InCurrentThirst, float InMaxThirst)
{
	this->ThirstBar->SetPercent((InMaxThirst - InCurrentThirst) / InMaxThirst);
}

void UW_HUD::UpdateHungerBar(float InCurrentHunger, float InMaxHunger)
{
	this->HungerBar->SetPercent((InMaxHunger -InCurrentHunger) / InMaxHunger);
}

void UW_HUD::UpdateStaminaBar(float InCurrentStamina, float InMaxStamina)
{
	this->StaminaBar->SetPercent(InCurrentStamina / InMaxStamina);
}

