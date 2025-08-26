// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Components/Equipments/DAEquipmentComponent.h"
#include "DAUsableEquipmentComponent.generated.h"

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAUsableEquipmentComponent : public UDAEquipmentComponent
{
    GENERATED_BODY()

public:
    virtual void UnEquip() override;
};
