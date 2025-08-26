// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/HUD/DAMainMenuHUDWidget.h"
#include "GameInstance/Interfaces/DAGameState.h"
#include "UI/Base/DAButton.h"

void UDAMainMenuHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    check(NewGameButton);
    check(QuitGameButton);
    
    NewGameButton->OnClicked().AddDynamic(this, &ThisClass::NewGameClicked);
    QuitGameButton->OnClicked().AddDynamic(this, &ThisClass::QuitGameClicked);
}

void UDAMainMenuHUDWidget::NewGameClicked()
{
    check(GetGameState());
    GetGameState()->NewGame();
}

void UDAMainMenuHUDWidget::LoadGameClicked()
{
    check(GetGameState());
    GetGameState()->LoadGame();
}

void UDAMainMenuHUDWidget::QuitGameClicked()
{
    check(GetGameState());
    GetGameState()->QuitGame();
}
