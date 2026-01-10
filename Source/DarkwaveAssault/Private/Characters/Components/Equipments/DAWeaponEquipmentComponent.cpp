// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/Equipments/DAWeaponEquipmentComponent.h"
#include "WorldObjects/Weapons/DAWeapon.h"

void UDAWeaponEquipmentComponent::UnEquip()
{
    Super::UnEquip();

    UnEquippedWeaponEvent.Broadcast();
}

void UDAWeaponEquipmentComponent::Equip(const FName& RowName)
{
    Super::Equip(RowName);

    ADAWeapon* Equipped = Cast<ADAWeapon>(GetEquippedActor());
    check(Equipped);
    EquipWeapon(Equipped);
}

void UDAWeaponEquipmentComponent::EquipWeapon(ADAWeapon* InWeapon)
{
    check(InWeapon);
    Weapon = InWeapon;

    EquippedWeaponChangedEvent.Broadcast(InWeapon);
}

FOnEquippedWeaponChanged& UDAWeaponEquipmentComponent::OnEquippedWeaponChanged()
{
    return EquippedWeaponChangedEvent;
}

FOnUnEquippedWeapon& UDAWeaponEquipmentComponent::OnUnEquippedWeapon()
{
    return UnEquippedWeaponEvent;
}
