// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/ArsenalUITags.h"

namespace ArsenalGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		UI_Layer_Main,
		"Arsenal.UI.Layer.Main",
		"Primary navigable screens.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		UI_Layer_Modal,
		"Arsenal.UI.Layer.Modal",
		"Dialogs that temporarily take focus and block lower layers.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		UI_Layer_Notification,
		"Arsenal.UI.Layer.Notification",
		"Non-modal notifications and toast messages.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		UI_Layer_Loading,
		"Arsenal.UI.Layer.Loading",
		"Loading overlays that temporarily block interaction.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		UI_Layer_Debug,
		"Arsenal.UI.Layer.Debug",
		"Development-only diagnostics and UI laboratory tools.");
}
