// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAHealth.generated.h"


UINTERFACE(MinimalAPI)
class UDAHealth : public UInterface
{
	GENERATED_BODY()
};


class DARKWAVEASSAULT_API IDAHealth
{
	GENERATED_BODY()

	
public:
    virtual bool IsDead() = 0;
};
