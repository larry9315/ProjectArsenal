// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/ArsenalPlayerController.h"

#include "UI/ArsenalRootUILayout.h"

UArsenalRootUILayout* AArsenalPlayerController::GetRootUILayout() const
{
	return RootUILayout;
}

void AArsenalPlayerController::BeginPlay()
{
	Super::BeginPlay();

	InitializeRootUILayout();
}

void AArsenalPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (RootUILayout)
	{
		RootUILayout->RemoveFromParent();
		RootUILayout = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}

void AArsenalPlayerController::InitializeRootUILayout()
{
	if (!IsLocalController() || RootUILayout)
	{
		return;
	}

	if (!ensureMsgf(RootLayoutClass, TEXT("RootLayoutClass is not configured on '%s'."), *GetName()))
	{
		return;
	}

	RootUILayout = CreateWidget<UArsenalRootUILayout>(this, RootLayoutClass);
	if (ensureMsgf(RootUILayout, TEXT("Failed to create the root UI layout for '%s'."), *GetName()))
	{
		RootUILayout->AddToPlayerScreen();
	}
}
