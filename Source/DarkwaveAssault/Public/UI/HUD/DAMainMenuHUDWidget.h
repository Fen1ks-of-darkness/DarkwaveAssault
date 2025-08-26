// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/HUD/DAHUDWidget.h"
#include "DAMainMenuHUDWidget.generated.h"

class UDAButton;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAMainMenuHUDWidget final : public UDAHUDWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidget))
    UDAButton* NewGameButton;

    UPROPERTY(meta = (BindWidget))
    UDAButton* LoadGameButton;

    UPROPERTY(meta = (BindWidget))
    UDAButton* QuitGameButton;

    virtual void NativeConstruct() override;

private:
    UFUNCTION()
    void NewGameClicked();

    UFUNCTION()
    void LoadGameClicked();

    UFUNCTION()
    void QuitGameClicked();
};
