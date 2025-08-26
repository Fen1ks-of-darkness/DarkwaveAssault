// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAGameState.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnLevelStartedLoading)
DECLARE_MULTICAST_DELEGATE(FOnLevelLoaded)

UINTERFACE(MinimalAPI)
class UDAGameState : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDAGameState
{
    GENERATED_BODY()

public:
    virtual void NewGame() = 0;
    virtual void ReturnToMainGame() = 0;
    virtual void QuitGame() const = 0;
    virtual void LevelLoaded() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;

    virtual FOnLevelStartedLoading& OnLevelStartedLoading() = 0;
    virtual FOnLevelLoaded& OnLevelLoaded() = 0;
};
