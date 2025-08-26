// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Inventory/DAInventorySlotWidget.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Core/BaseTypes/DACoreTypes.h"
#include "Core/Helpers/DAItemHelper.h"

void UDAInventorySlotWidget::NativeConstruct()
{
    Super::NativeConstruct();

    check(InventorySlotButton);
    InventorySlotButton->OnClicked.AddUniqueDynamic(this, &ThisClass::InventorySlotClicked);
}

void UDAInventorySlotWidget::InventorySlotClicked()
{
    OnInventorySlotClicked.Broadcast(ItemSlot.RowName);
}

bool UDAInventorySlotWidget::IsActive() const
{
    return ItemSlot.bIsActive;
}

void UDAInventorySlotWidget::SetItem(const FDAItemSlot& InItemSlot)
{
    check(ItemName);
    check(Thumbnail);

    ItemSlot = InItemSlot;

    const FDAItemInfo* ItemInfo = FDAItemHelper::GetInfo(ItemSlot.RowName);
    check(ItemInfo);
    Thumbnail->SetBrushFromTexture(ItemInfo->Thumbnail);
    ItemName->SetText(GetItemNameText(ItemInfo->Name));
}

FText UDAInventorySlotWidget::GetItemNameText(const FText& Name) const
{
    return FText::Format(FTextFormat::FromString("{0}"), ItemSlot.Count);
}
