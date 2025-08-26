// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DARowName.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UDARowName : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDARowName
{
    GENERATED_BODY()

public:
    virtual void SetRowName(const FName& InRowName) = 0;
    virtual FName GetRowName() const = 0;
};
