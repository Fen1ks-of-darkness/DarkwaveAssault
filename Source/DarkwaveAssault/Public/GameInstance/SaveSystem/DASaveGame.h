// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "DASaveGame.generated.h"

UCLASS()
class DARKWAVEASSAULT_API UDASaveGame final : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY()
    FString CurrentLevel;

    UPROPERTY()
    FVector PlayerLocation;

    UPROPERTY()
    FRotator PlayerRotation;

    UPROPERTY()
    float PlayerHealth;
};
