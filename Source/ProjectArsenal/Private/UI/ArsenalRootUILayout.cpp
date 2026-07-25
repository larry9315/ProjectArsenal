// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/ArsenalRootUILayout.h"

#include "CommonActivatableWidget.h"
#include "UI/ArsenalUITags.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

void UArsenalRootUILayout::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	LayerStacks.Reset();
	RegisterLayer(ArsenalGameplayTags::UI_Layer_Main, MainLayerStack);
	RegisterLayer(ArsenalGameplayTags::UI_Layer_Modal, ModalLayerStack);
	RegisterLayer(ArsenalGameplayTags::UI_Layer_Notification, NotificationLayerStack);
	RegisterLayer(ArsenalGameplayTags::UI_Layer_Loading, LoadingLayerStack);
	RegisterLayer(ArsenalGameplayTags::UI_Layer_Debug, DebugLayerStack);
}

UCommonActivatableWidgetStack* UArsenalRootUILayout::GetLayerStack(FGameplayTag LayerTag) const
{
	if (const TObjectPtr<UCommonActivatableWidgetStack>* LayerStack = LayerStacks.Find(LayerTag))
	{
		return LayerStack->Get();
	}

	return nullptr;
}

UCommonActivatableWidget* UArsenalRootUILayout::PushWidgetToLayer(
	FGameplayTag LayerTag,
	TSubclassOf<UCommonActivatableWidget> WidgetClass)
{
	UCommonActivatableWidgetStack* LayerStack = GetLayerStack(LayerTag);
	if (!ensureMsgf(LayerStack, TEXT("No UI stack is registered for layer '%s'."), *LayerTag.ToString()))
	{
		return nullptr;
	}

	if (!ensureMsgf(WidgetClass, TEXT("Cannot push an empty widget class to layer '%s'."), *LayerTag.ToString()))
	{
		return nullptr;
	}

	return LayerStack->AddWidget<UCommonActivatableWidget>(WidgetClass);
}

void UArsenalRootUILayout::RegisterLayer(
	FGameplayTag LayerTag,
	UCommonActivatableWidgetStack* LayerStack)
{
	if (ensureMsgf(LayerTag.IsValid(), TEXT("Cannot register an invalid UI layer tag."))
		&& ensureMsgf(LayerStack, TEXT("Cannot register a null UI stack for layer '%s'."), *LayerTag.ToString()))
	{
		LayerStacks.Add(LayerTag, LayerStack);
	}
}
