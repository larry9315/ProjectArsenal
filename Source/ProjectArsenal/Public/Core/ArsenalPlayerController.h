// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameFramework/PlayerController.h"

#include "ArsenalPlayerController.generated.h"

class UArsenalRootUILayout;

/**
 * Player controller responsible for creating one root UI layout for its local player.
 */
UCLASS(Abstract, Blueprintable)
class PROJECTARSENAL_API AArsenalPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Arsenal|UI")
	UArsenalRootUILayout* GetRootUILayout() const;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Blueprint-configured root layout class created for this local player. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Arsenal|UI")
	TSubclassOf<UArsenalRootUILayout> RootLayoutClass;

	/** The root layout instance owned by this local player controller. */
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Arsenal|UI")
	TObjectPtr<UArsenalRootUILayout> RootUILayout;

private:
	void InitializeRootUILayout();
};
