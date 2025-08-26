// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Controllers/DAPlayerController.h"
#include "DAMainMenuPlayerController.generated.h"

UCLASS()
class DARKWAVEASSAULT_API ADAMainMenuPlayerController final : public ADAPlayerController
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
};
