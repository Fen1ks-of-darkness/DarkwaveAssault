// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAInteract.generated.h"

UINTERFACE(MinimalAPI)
class UDAInteract : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDAInteract
{
    GENERATED_BODY()

public:
    virtual void Interact(AActor* OtherActor) = 0;
    virtual void OnEnter() = 0;
    virtual void OnLeave() = 0;
};
