// Copyright Epic Games, Inc. All Rights Reserved.

#include "HUD/DAHUD.h"
#include "Blueprint/UserWidget.h"

void ADAHUD::BeginPlay()
{
    Super::BeginPlay();

    UUserWidget* UserWidget = CreateWidget<UUserWidget>(GetOwningPlayerController(), HUDWidgetClass);
    check(UserWidget);
    UserWidget->AddToViewport();
}
