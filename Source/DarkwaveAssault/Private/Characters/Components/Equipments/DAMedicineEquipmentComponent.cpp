// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/Equipments/DAMedicineEquipmentComponent.h"

IDAUsableItem* UDAMedicineEquipmentComponent::UsableItem() const
{
    return Cast<IDAUsableItem>(GetEquippedActor());
}

void UDAMedicineEquipmentComponent::UnEquip()
{
    Super::UnEquip();
}

void UDAMedicineEquipmentComponent::StartUse()
{
    if (UsableItem())
    {
        UsableItem()->StartUse();
    }
}

void UDAMedicineEquipmentComponent::StopUse()
{
    if (UsableItem())
    {
        UsableItem()->StopUse();
    }
}

void UDAMedicineEquipmentComponent::Use()
{
}
