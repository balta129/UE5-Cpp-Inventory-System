// Copyright (c) 2024 Synty Studios Limited. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "I_Highlatable.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UI_Highlatable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class POLYGONAPOCALYPSE_API II_Highlatable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent)
	void Highlight();

	UFUNCTION(BlueprintNativeEvent)
	void UnHighlight();
};
