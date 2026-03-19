// Copyright (c) 2024 Synty Studios Limited. All rights reserved.


#include "Items/Components/HighlatableComponent/HighlatableStaticMeshComponent.h"

void UHighlatableStaticMeshComponent::Highlight_Implementation()
{
	II_Highlatable::Highlight_Implementation();
	this->SetOverlayMaterial(this->HighlightMaterial);
}

void UHighlatableStaticMeshComponent::UnHighlight_Implementation()
{
	II_Highlatable::UnHighlight_Implementation();
	this->SetOverlayMaterial(nullptr);
}
