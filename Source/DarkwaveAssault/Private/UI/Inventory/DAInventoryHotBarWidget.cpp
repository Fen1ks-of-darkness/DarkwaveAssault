// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Inventory/DAInventoryHotBarWidget.h"
#include "Components/PanelWidget.h"
#include "Core/BaseTypes/DACoreTypes.h"
#include "Core/Helpers/DAItemHelper.h"
#include "Core/Interfaces/DAInventory.h"
#include "UI/Inventory/DAInventorySlotWidget.h"

void UDAInventoryHotBarWidget::SetInventory(IDAInventory* InInventory)
{
    check(InInventory);
    Inventory = InInventory;
    Inventory->OnInventoryChanged().AddUObject(this, &ThisClass::Update);
    Update();
}

void UDAInventoryHotBarWidget::Update()
{
    Super::Update();

    check(Inventory);
    check(PanelWidget);
    check(InventorySlotWidgetClass);

    PanelWidget->ClearChildren();
    const TMap<FName, uint32>& Items = Inventory->GetItems();
    for (const TPair<FName, uint32>& Item : Items)
    {
        UDAInventorySlotWidget* InventorySlotWidget =
            CreateWidget<UDAInventorySlotWidget>(this, InventorySlotWidgetClass);
        check(InventorySlotWidget);

        const FDAItemSlot ItemSlot{Item.Key, Item.Value, IsEquppied(Item.Key)};
        const FDAItemInfo* ItemInfo = FDAItemHelper::GetInfo(Item.Key);
        if (ItemInfo->InventoryType == EDAInventoryType::InventoryHotbarItem)
        {
            InventorySlotWidget->SetItem(ItemSlot);
            PanelWidget->AddChild(InventorySlotWidget);
        }
    }
}

bool UDAInventoryHotBarWidget::IsEquppied(const FName& RowName)
{
    return false;
}
