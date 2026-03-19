// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Components/HUDComponent/HUDComponent.h"
UHUDComponent::UHUDComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UHUDComponent::BeginPlay()
{
	Super::BeginPlay();
	if (this->HUDWidgetClass)
	{
		this->HUDWidgetInstance = CreateWidget<UW_HUD>(GetWorld(), this->HUDWidgetClass);
		this->HUDWidgetInstance->AddToViewport();
	}
}

void UHUDComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

