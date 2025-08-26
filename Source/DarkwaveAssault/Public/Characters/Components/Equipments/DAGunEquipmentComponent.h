// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Components/Equipments/DAWeaponEquipmentComponent.h"
#include "Core/Interfaces/DAFightingWeapon.h"
#include "DAGunEquipmentComponent.generated.h"

UCLASS()
class DARKWAVEASSAULT_API UDAGunEquipmentComponent final : public UDAWeaponEquipmentComponent, public IDAFightingWeapon
{
    GENERATED_BODY()

public:
    virtual void Fire() override;
    virtual void Reload() override;
    virtual void StartFire() override;
    virtual void StopFire() override;

protected:
    IDAFightingWeapon* GetFightingWeapon() const;
};
