// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/Interfaces/DAUsableItem.h"
#include "WorldObjects/UsableItems/DAUsable.h"
#include "DAMedicine.generated.h"

class USoundBase;
class IDAInventory;
class UDAHealthComponent;
class UDAMedicineEquipmentComponent;

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADAMedicine final : public ADAUsable, public IDAUsableItem
{
    GENERATED_BODY()

public:
    virtual void Use() override;
    virtual void StartUse() override;
    virtual void StopUse() override;

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    float HealTick = 0.1f;

    virtual void BeginPlay() override;
    void SetHealAmount(float const InHealAmount);

    UDAMedicineEquipmentComponent* MedicineComponent;
    FTimerHandle TimerHandle;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings|Sound")
    USoundBase* UseSound;

    IDAInventory* InventoryOwner;
    float HealAmount;
};
