// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameInstance/Interfaces/DAGameState.h"
#include "DAGameInstance.generated.h"

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAGameInstance final : public UGameInstance, public IDAGameState
{
    GENERATED_BODY()

public:
    UPROPERTY()
    FVector LoadPlayerLocation;

    UPROPERTY()
    FRotator LoadPlayerRotation;

    UPROPERTY()
    float LoadPlayerHealth;

    virtual void NewGame() override;
    virtual void ReturnToMainGame() override;
    virtual void QuitGame() const override;
    virtual void LevelLoaded() override;
    virtual void SaveGame() override;
    virtual void LoadGame() override;

    virtual FOnLevelStartedLoading& OnLevelStartedLoading() override;
    virtual FOnLevelLoaded& OnLevelLoaded() override;

    bool bShouldRestorePlayer = false;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings|Levels")
    TSoftObjectPtr<UWorld> GameLevel;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Levels")
    TSoftObjectPtr<UWorld> MainMenuLevel;

    UPROPERTY()
    FString SaveSlotGame = TEXT("PlayerSaveSlot");

    UPROPERTY()
    int32 UserIndex = 0;

    void StartOpeningLevel(const TSoftObjectPtr<UWorld>& Level);
    void OpenLevel() const;

    TSoftObjectPtr<UWorld> LoadingLevel;
    const float DelayBeforeLoading = 0.5f;

    FOnLevelStartedLoading OnLevelStartedLoadingEvent;
    FOnLevelLoaded OnLevelLoadedEvent;
};
