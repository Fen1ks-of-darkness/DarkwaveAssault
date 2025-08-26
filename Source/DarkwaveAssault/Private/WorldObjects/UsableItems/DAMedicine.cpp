// Copyright Epic Games, Inc. All Rights Reserved.

#include "WorldObjects/UsableItems/DAMedicine.h"
#include "Characters/Components/DAHealthComponent.h"
#include "Characters/Components/Equipments/DAMedicineEquipmentComponent.h"
#include "Characters/Interfaces/DAPlayerPawn.h"
#include "Core/Helpers/DAHelperFunctions.h"
#include "Core/Helpers/DAItemHelper.h"
#include "Core/Interfaces/DAInventory.h"

void ADAMedicine::BeginPlay()
{
    InventoryOwner = FDAHelperFunctions::GetComponentByInterface<IDAInventory>(GetOwner());
}

void ADAMedicine::StartUse()
{
    GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &ThisClass::Use, HealTick);
}

void ADAMedicine::StopUse()
{
    GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
}

void ADAMedicine::Use()
{
    check(InventoryOwner);
    check(GetWorld());

    IDAPlayerPawn* PlayerPawn = Cast<IDAPlayerPawn>(GetOwner());
    float const MaxHealth = PlayerPawn->GetMaxHealth();
    float const CurrentHealth = PlayerPawn->GetCurrentHealth();

    if (InventoryOwner->HasItem(GetRowName()) && CurrentHealth < MaxHealth)
    {
        SetHealAmount(FDAItemHelper::GetHealthHeal(GetRowName()));
        PlayerPawn->Heal(HealAmount);
        InventoryOwner->RemoveItem(GetRowName(), 1);

        if (InventoryOwner->GetCountByRowName(GetRowName()) == 0)
        {
            MedicineComponent = PlayerPawn->GetMedicineEquipmentComponent();
            MedicineComponent->UnEquip();
        }
        return;
    }
}

void ADAMedicine::SetHealAmount(float const InHealAmount)
{
    HealAmount = InHealAmount;
}