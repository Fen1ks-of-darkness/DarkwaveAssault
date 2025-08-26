// Copyright Epic Games, Inc. All Rights Reserved.

#include "GameInstance/DALevelScriptActor.h"
#include "GameInstance/Interfaces/DAGameState.h"

void ADALevelScriptActor::BeginPlay()
{
    Super::BeginPlay();

    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &ThisClass::TestDelay, 0.5f);
}

void ADALevelScriptActor::TestDelay() const
{
    IDAGameState* GameState = Cast<IDAGameState>(GetGameInstance());
    check(GameState);
    GameState->LevelLoaded();
}
