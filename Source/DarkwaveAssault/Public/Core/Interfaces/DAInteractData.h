// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAInteractData.generated.h"

UINTERFACE(MinimalAPI)
class UDAInteractData : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDAInteractData
{
    GENERATED_BODY()

public:
    virtual void SetObjectThumbnail(UTexture2D* Thumbnail) = 0;
};
