// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAHUDPlayerController.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnToggleWidget)

UINTERFACE(MinimalAPI)
class UDAHUDPlayerController : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDAHUDPlayerController
{
    GENERATED_BODY()

public:
    virtual void ContinueGame() = 0;
    virtual FOnToggleWidget& OnToggleInventoryWidget() = 0;
    virtual FOnToggleWidget& OnTogglePauseWidget() = 0;
};
