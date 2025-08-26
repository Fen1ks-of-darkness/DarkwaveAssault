// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/DAUserWidget.h"
#include "DAPauseWidget.generated.h"

class UDAButton;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAPauseWidget final : public UDAUserWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidget))
    UDAButton* ContinueGameButton;

    UPROPERTY(meta = (BindWidget))
    UDAButton* SaveGameButton;

    UPROPERTY(meta = (BindWidget))
    UDAButton* LoadGameButton;

    UPROPERTY(meta = (BindWidget))
    UDAButton* BackToMainMenuButton;

    UPROPERTY(meta = (BindWidget))
    UDAButton* QuitGameButton;

    virtual void NativeConstruct() override;

private:
    UFUNCTION()
    void ContinueGameClicked();

    UFUNCTION()
    void SaveGameClicked();

    UFUNCTION()
    void LoadGameClicked();

    UFUNCTION()
    void ReturnToMainMenuClicked();

    UFUNCTION()
    void QuitGameClicked();
};
