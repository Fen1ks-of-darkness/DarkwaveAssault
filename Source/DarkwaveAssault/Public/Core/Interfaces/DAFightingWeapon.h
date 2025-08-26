// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAFightingWeapon.generated.h"

UINTERFACE(MinimalAPI)
class UDAFightingWeapon : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDAFightingWeapon
{
    GENERATED_BODY()

public:
    virtual void Fire() = 0;
    virtual void Reload() = 0;
    virtual void StartFire() = 0;
    virtual void StopFire() = 0;
};
