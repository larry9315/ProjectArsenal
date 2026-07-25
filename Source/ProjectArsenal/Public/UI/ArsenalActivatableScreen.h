// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CommonActivatableWidget.h"

#include "ArsenalActivatableScreen.generated.h"

/**
 * Base class for full-screen Project Arsenal UI.
 *
 * Screens participate in Common UI activation, restore focus when returning
 * from a child screen, and deactivate when they handle the Back action.
 * Blueprint children can use Common UI's inherited activation events and
 * Get Desired Focus Target event for presentation-specific behavior.
 */
UCLASS(Abstract, Blueprintable)
class PROJECTARSENAL_API UArsenalActivatableScreen : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UArsenalActivatableScreen(const FObjectInitializer& ObjectInitializer);
};
