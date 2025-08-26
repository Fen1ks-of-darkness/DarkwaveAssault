// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Engine/DeveloperSettings.h"
#include "InputMappingContext.h"
#include "DAGameSettings.generated.h"

UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "'Game Settings'"))
class DARKWAVEASSAULT_API UDAGameSettings : public UDeveloperSettings
{
    GENERATED_BODY()

public:
    UPROPERTY(Config, EditDefaultsOnly, Category = "Input")
    TSoftObjectPtr<UDataTable> ItemsDataTable;

    UPROPERTY(Config, EditDefaultsOnly, Category = "Input")
    TSoftObjectPtr<UInputMappingContext> InputMappingContext;
};
