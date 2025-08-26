// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAUsableItem.generated.h"

UINTERFACE(MinimalAPI)
class UDAUsableItem : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDAUsableItem
{
    GENERATED_BODY()

public:
    virtual void Use() = 0;
    virtual void StartUse() = 0;
    virtual void StopUse() = 0;
};
