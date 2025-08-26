// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Inventory/Strategies/DAPlayerInventoryStrategy.h"
#include "Characters/Interfaces/DAEquipment.h"
#include "Core/Helpers/DAItemHelper.h"

void UDAPlayerInventoryStrategy::ClickedItem(const FName& RowName) const
{
    Super::ClickedItem(RowName);

    check(Player);

    const EDAItemType ItemType = FDAItemHelper::GetType(RowName);

    if (ItemsTypeAndEquipmentClassesMatching.Contains(ItemType))
    {
        const TSubclassOf<UActorComponent> EquipmentClass = ItemsTypeAndEquipmentClassesMatching[ItemType];
        IDAEquipment* Equipment = Cast<IDAEquipment>(Player->GetComponentByClass(EquipmentClass));
        Equipment->ToggleEquip(RowName);
    }
}

void UDAPlayerInventoryStrategy::SetPlayer(AActor* InPlayer)
{
    Player = InPlayer;
}
