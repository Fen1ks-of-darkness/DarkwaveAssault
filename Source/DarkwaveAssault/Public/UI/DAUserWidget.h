// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DAUserWidget.generated.h"

class UWidgetAnimation;
class IDAGameState;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAUserWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    void Show();
    void Hide();
    void Toggle();

protected:
    UPROPERTY(Transient, meta = (BindWidgetAnimOptional))
    UWidgetAnimation* HideAnimation;

    virtual void Update();

    FTimerManager& GetWorldTimerManager() const;
    IDAGameState* GetGameState() const;

private:
    UFUNCTION()
    void HideAnimationFinished();

    FWidgetAnimationDynamicEvent OnAnimationFinishedEvent;
};
