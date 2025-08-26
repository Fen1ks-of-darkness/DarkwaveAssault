// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAPlayerPawn.generated.h"

class UDAMedicineEquipmentComponent;

UINTERFACE(MinimalAPI)
class UDAPlayerPawn : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDAPlayerPawn
{
    GENERATED_BODY()

public:
    virtual void Heal(const float InRegeneration) = 0;
    virtual void UnEquipAllItems() = 0;
    virtual float GetMaxHealth() const = 0;
    virtual float GetCurrentHealth() const = 0;
    virtual UDAMedicineEquipmentComponent* GetMedicineEquipmentComponent() = 0;

};
