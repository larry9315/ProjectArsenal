// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CommonUserWidget.h"
#include "GameplayTagContainer.h"

#include "ArsenalRootUILayout.generated.h"

class UCommonActivatableWidget;
class UCommonActivatableWidgetStack;

/**
 * Root container that routes activatable widgets to Project Arsenal UI layers.
 *
 * Blueprint subclasses must provide the five named Common UI stacks declared
 * with BindWidget below. Their visual order is controlled by the Blueprint
 * hierarchy; this class owns only registration and routing.
 */
UCLASS(Abstract, Blueprintable)
class PROJECTARSENAL_API UArsenalRootUILayout : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	/** Returns the stack registered for LayerTag, or nullptr when it is unknown. */
	UFUNCTION(BlueprintPure, Category = "Arsenal|UI")
	UCommonActivatableWidgetStack* GetLayerStack(FGameplayTag LayerTag) const;

	/** Creates and pushes an activatable widget onto the requested layer. */
	UFUNCTION(BlueprintCallable, Category = "Arsenal|UI", meta = (DeterminesOutputType = "WidgetClass"))
	UCommonActivatableWidget* PushWidgetToLayer(
		FGameplayTag LayerTag,
		TSubclassOf<UCommonActivatableWidget> WidgetClass);

protected:
	virtual void NativeOnInitialized() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetStack> MainLayerStack;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetStack> ModalLayerStack;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetStack> NotificationLayerStack;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetStack> LoadingLayerStack;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetStack> DebugLayerStack;

private:
	void RegisterLayer(FGameplayTag LayerTag, UCommonActivatableWidgetStack* LayerStack);

	UPROPERTY(Transient)
	TMap<FGameplayTag, TObjectPtr<UCommonActivatableWidgetStack>> LayerStacks;
};
