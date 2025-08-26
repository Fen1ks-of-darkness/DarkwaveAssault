// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Inventory/DAInventoryWidget.h"
#include "Components/PanelWidget.h"
#include "Characters/Interfaces/DAEquipment.h"
#include "Core/Interfaces/DAInventory.h"
#include "UI/Inventory/DAInventorySlotWidget.h"
#include "UI/Inventory/Strategies/DAInventoryStrategy.h"

void UDAInventoryWidget::SetInventory(IDAInventory* InInventory)
{
    check(InInventory);
    Inventory = InInventory;
    Inventory->OnInventoryChanged().AddUObject(this, &ThisClass::Update);
    Update();
}

void UDAInventoryWidget::SetStrategy(UDAInventoryStrategy* InStrategy)
{
    Strategy = InStrategy;
}

void UDAInventoryWidget::Update()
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
        InventorySlotWidget->SetItem(ItemSlot);
        InventorySlotWidget->OnInventorySlotClicked.AddUObject(this, &ThisClass::InventorySlotClicked);

        PanelWidget->AddChild(InventorySlotWidget);
    }
}

bool UDAInventoryWidget::IsEquppied(const FName& RowName)
{
    for (const IDAEquipment* Equipment : Equipments)
    {
        check(Equipment);
        if (Equipment->GetEquippedItemRowName().IsEqual(RowName)) return true;
    }
    return false;
}

void UDAInventoryWidget::InventorySlotClicked(const FName& RowName)
{
    check(Strategy);
    Strategy->ClickedItem(RowName);
    Update();
}
