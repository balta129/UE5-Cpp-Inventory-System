// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "I_Highlatable.h"
#include "Components/StaticMeshComponent.h"
#include "HighlatableStaticMeshComponent.generated.h"

/**
 * 
 */
UCLASS()
class POLYGONAPOCALYPSE_API UHighlatableStaticMeshComponent : public UStaticMeshComponent, public II_Highlatable
{
	GENERATED_BODY()
public:
	virtual void Highlight_Implementation() override;
	virtual void UnHighlight_Implementation() override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Materials")
	UMaterialInterface* HighlightMaterial;
};
