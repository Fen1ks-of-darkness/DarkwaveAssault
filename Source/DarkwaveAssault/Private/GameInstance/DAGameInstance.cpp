// Copyright Epic Games, Inc. All Rights Reserved.

#include "GameInstance/DAGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Characters/DAPlayerCharacter.h"
#include "GameInstance/SaveSystem/DASaveGame.h"

void UDAGameInstance::NewGame()
{
    StartOpeningLevel(GameLevel);
}

void UDAGameInstance::StartOpeningLevel(const TSoftObjectPtr<UWorld>& Level)
{
    check(GetWorld());

    LoadingLevel = Level;
    OnLevelStartedLoadingEvent.Broadcast();

    UGameplayStatics::SetGamePaused(this, false);
    FTimerHandle TimerHandle;
    GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &ThisClass::OpenLevel, DelayBeforeLoading);
}

void UDAGameInstance::OpenLevel() const
{
    UGameplayStatics::OpenLevelBySoftObjectPtr(this, LoadingLevel);
}

void UDAGameInstance::ReturnToMainGame()
{
    StartOpeningLevel(MainMenuLevel);
}

void UDAGameInstance::QuitGame() const
{
    UKismetSystemLibrary::QuitGame(this, GetPrimaryPlayerController(), EQuitPreference::Quit, true);
}

void UDAGameInstance::LevelLoaded()
{
    OnLevelLoadedEvent.Broadcast();
}

void UDAGameInstance::SaveGame()
{
    UDASaveGame* SaveGameInstance =
        Cast<UDASaveGame>(UGameplayStatics::CreateSaveGameObject(UDASaveGame::StaticClass()));
    check(GetWorld());
    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    ADAPlayerCharacter* PlayerCharacter = Cast<ADAPlayerCharacter>(PlayerController->GetPawn());

    check(SaveGameInstance);
    check(PlayerController);
    if (PlayerCharacter)
    {
        SaveGameInstance->PlayerLocation = PlayerCharacter->GetActorLocation();
        SaveGameInstance->PlayerRotation = PlayerCharacter->GetActorRotation();
        SaveGameInstance->PlayerHealth = PlayerCharacter->GetCurrentHealth();
        SaveGameInstance->CurrentLevel = GetWorld()->GetOuter()->GetPathName();
    }
    UGameplayStatics::SaveGameToSlot(SaveGameInstance, SaveSlotGame, UserIndex);
}

void UDAGameInstance::LoadGame()
{
    UDASaveGame* LoadedGame = Cast<UDASaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotGame, UserIndex));

    FSoftObjectPath SoftPath(LoadedGame->CurrentLevel);

    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    ADAPlayerCharacter* PlayerCharacter = Cast<ADAPlayerCharacter>(PlayerController->GetPawn());

    check(LoadedGame);
    check(PlayerController);
    check(PlayerCharacter);
    LoadingLevel = TSoftObjectPtr<UWorld>(SoftPath);
    LoadPlayerLocation = LoadedGame->PlayerLocation;
    LoadPlayerRotation = LoadedGame->PlayerRotation;
    LoadPlayerHealth = LoadedGame->PlayerHealth;
    bShouldRestorePlayer = true;

    StartOpeningLevel(LoadingLevel);
}

FOnLevelStartedLoading& UDAGameInstance::OnLevelStartedLoading()
{
    return OnLevelStartedLoadingEvent;
}

FOnLevelLoaded& UDAGameInstance::OnLevelLoaded()
{
    return OnLevelLoadedEvent;
}
