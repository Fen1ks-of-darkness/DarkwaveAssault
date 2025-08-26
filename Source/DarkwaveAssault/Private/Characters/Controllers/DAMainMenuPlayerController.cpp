// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Controllers/DAMainMenuPlayerController.h"

void ADAMainMenuPlayerController::BeginPlay()
{
    Super::BeginPlay();

    bShowMouseCursor = true;
    SetInputMode(FInputModeUIOnly());
}
