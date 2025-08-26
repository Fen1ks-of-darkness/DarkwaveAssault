// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Characters/Controllers/DAPlayerController.h"
#include "Characters/Interfaces/DAHUDPlayerController.h"
#include "DAGamePlayerController.generated.h"

class UInputAction;

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADAGamePlayerController final : public ADAPlayerController, public IDAHUDPlayerController
{
    GENERATED_BODY()

public:
    virtual void ContinueGame() override;
    virtual FOnToggleWidget& OnToggleInventoryWidget() override;
    virtual FOnToggleWidget& OnTogglePauseWidget() override;

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    UInputAction* InventoryAction;

    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    UInputAction* PauseAction;

    void ToggleInventoryWidget();
    void TogglePauseWidget();
    void UpdateInputMode();

    FOnToggleWidget OnToggleInventoryWidgetEvent;
    FOnToggleWidget OnTogglePauseWidgetEvent;

    bool bIsInventoryShown = false;
    bool bIsPauseShown = false;
};
