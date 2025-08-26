// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/HUD/DAHUDWidget.h"
#include "GameInstance/Interfaces/DAGameState.h"
#include "UI/Loading/DALoadingScreenWidget.h"

void UDAHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    check(LoadingScreenWidget);
    IDAGameState* GameState = GetGameState();
    check(GameState);
    GameState->OnLevelStartedLoading().AddUObject(LoadingScreenWidget, &ThisClass::Show);
    GameState->OnLevelLoaded().AddUObject(LoadingScreenWidget, &ThisClass::Hide);
}
