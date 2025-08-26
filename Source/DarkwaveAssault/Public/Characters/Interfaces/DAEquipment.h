// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAEquipment.generated.h"

UINTERFACE(MinimalAPI)
class UDAEquipment : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDAEquipment
{
    GENERATED_BODY()

public:
    virtual void ToggleEquip(const FName& RowName) = 0;
    virtual FName GetEquippedItemRowName() const = 0;
    virtual bool IsEquipped() = 0;
};
