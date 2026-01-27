// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Components/Equipments/DAEquipmentComponent.h"
#include "DAWeaponEquipmentComponent.generated.h"

class ADAWeapon;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnEquippedWeaponChanged, ADAWeapon*);
DECLARE_MULTICAST_DELEGATE(FOnUnEquippedWeapon);

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAWeaponEquipmentComponent : public UDAEquipmentComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Setting")
    ADAWeapon* Weapon;

    FOnEquippedWeaponChanged& OnEquippedWeaponChanged();
    FOnUnEquippedWeapon& OnUnEquippedWeapon();

protected:
    virtual void Equip(const FName& RowName) override;
    virtual void UnEquip() override;
    void EquipWeapon(ADAWeapon* InWeapon);

private:
    FOnEquippedWeaponChanged EquippedWeaponChangedEvent;
    FOnUnEquippedWeapon UnEquippedWeaponEvent;
};
