// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAAiming.generated.h"

UINTERFACE(MinimalAPI)
class UDAAiming : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDAAiming
{
    GENERATED_BODY()

public:
    virtual bool IsAiming() = 0;
};
