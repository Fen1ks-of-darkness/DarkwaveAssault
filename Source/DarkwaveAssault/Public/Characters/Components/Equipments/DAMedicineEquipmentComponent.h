// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Components/Equipments/DAUsableEquipmentComponent.h"
#include "Core/Interfaces/DAUsableItem.h"
#include "DAMedicineEquipmentComponent.generated.h"

UCLASS()
class DARKWAVEASSAULT_API UDAMedicineEquipmentComponent final : public UDAUsableEquipmentComponent, public IDAUsableItem
{
    GENERATED_BODY()

public:
    virtual void Use() override;
    virtual void StartUse() override;
    virtual void StopUse() override;
    virtual void UnEquip() override;

protected:
    IDAUsableItem* UsableItem() const;
};
