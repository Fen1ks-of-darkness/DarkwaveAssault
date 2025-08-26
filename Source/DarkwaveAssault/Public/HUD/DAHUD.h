// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "DAHUD.generated.h"

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADAHUD final : public AHUD
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    TSubclassOf<UUserWidget> HUDWidgetClass;
};
