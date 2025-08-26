// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/Equipments/DAGunEquipmentComponent.h"

IDAFightingWeapon* UDAGunEquipmentComponent::GetFightingWeapon() const
{
    return Cast<IDAFightingWeapon>(GetEquippedActor());
}

void UDAGunEquipmentComponent::Fire()
{
    if (GetFightingWeapon())
    {
        GetFightingWeapon()->StartFire();
    }
}

void UDAGunEquipmentComponent::StopFire()
{
    if (GetFightingWeapon())
    {
        GetFightingWeapon()->StopFire();
    }
}

void UDAGunEquipmentComponent::Reload()
{
    if (GetFightingWeapon())
    {
        GetFightingWeapon()->Reload();
    }
}

void UDAGunEquipmentComponent::StartFire()
{
}
