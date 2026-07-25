// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/ArsenalActivatableScreen.h"

UArsenalActivatableScreen::UArsenalActivatableScreen(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsBackHandler = true;
	bSupportsActivationFocus = true;
	bAutoRestoreFocus = true;
}
