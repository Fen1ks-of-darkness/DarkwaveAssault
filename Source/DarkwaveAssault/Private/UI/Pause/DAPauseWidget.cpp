// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Pause/DAPauseWidget.h"
#include "Characters/Interfaces/DAHUDPlayerController.h"
#include "GameInstance/Interfaces/DAGameState.h"
#include "UI/Base/DAButton.h"

void UDAPauseWidget::NativeConstruct()
{
    Super::NativeConstruct();

    check(ContinueGameButton);
    check(BackToMainMenuButton);
    check(QuitGameButton);

    ContinueGameButton->OnClicked().AddDynamic(this, &ThisClass::ContinueGameClicked);
    SaveGameButton->OnClicked().AddDynamic(this, &ThisClass::SaveGameClicked);
    LoadGameButton->OnClicked().AddDynamic(this, &ThisClass::LoadGameClicked);
    BackToMainMenuButton->OnClicked().AddDynamic(this, &ThisClass::ReturnToMainMenuClicked);
    QuitGameButton->OnClicked().AddDynamic(this, &ThisClass::QuitGameClicked);
}

void UDAPauseWidget::ContinueGameClicked()
{
    IDAHUDPlayerController* HUDPlayerController = Cast<IDAHUDPlayerController>(GetOwningPlayer());
    check(HUDPlayerController);
    HUDPlayerController->ContinueGame();
}

void UDAPauseWidget::SaveGameClicked()
{
    check(GetGameState());
    GetGameState()->SaveGame();
}

void UDAPauseWidget::LoadGameClicked()
{
    check(GetGameState());
    GetGameState()->LoadGame();
}

void UDAPauseWidget::ReturnToMainMenuClicked()
{
    check(GetGameState());
    GetGameState()->ReturnToMainGame();
}

void UDAPauseWidget::QuitGameClicked()
{
    check(GetGameState());
    GetGameState()->QuitGame();
}
