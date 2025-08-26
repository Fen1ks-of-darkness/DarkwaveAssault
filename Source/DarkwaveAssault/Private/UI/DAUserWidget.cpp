// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/DAUserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameInstance/Interfaces/DAGameState.h"

void UDAUserWidget::Show()
{
    if (IsVisible()) return;
    SetVisibility(ESlateVisibility::Visible);
}

void UDAUserWidget::Hide()
{
    if (!IsVisible()) return;
    if (HideAnimation)
    {
        StopAllAnimations();
        OnAnimationFinishedEvent.BindDynamic(this, &ThisClass::HideAnimationFinished);
        BindToAnimationFinished(HideAnimation, OnAnimationFinishedEvent);
        PlayAnimation(HideAnimation);
    }
    else
    {
        HideAnimationFinished();
    }
}

void UDAUserWidget::HideAnimationFinished()
{
    SetVisibility(ESlateVisibility::Hidden);
}

void UDAUserWidget::Toggle()
{
    IsVisible() ? Hide() : Show();
}

FTimerManager& UDAUserWidget::GetWorldTimerManager() const
{
    check(GetWorld());
    return GetWorld()->GetTimerManager();
}

IDAGameState* UDAUserWidget::GetGameState() const
{
    return Cast<IDAGameState>(UGameplayStatics::GetGameInstance(this));
}

void UDAUserWidget::Update()
{
}
