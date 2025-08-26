// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/Components/DAInventoryComponent.h"

void UDAInventoryComponent::AddItem(const FName& RowName, const uint32 Count)
{
    check(!RowName.IsNone());
    check(Count > 0);
    if (Items.Contains(RowName))
    {
        Items[RowName] += Count;
    }
    else
    {
        Items.Add(RowName, Count);
    }
    OnInventoryChangedEvent.Broadcast();
    OnAddedItemEvent.Broadcast(RowName, Count);
}

const TMap<FName, uint32>& UDAInventoryComponent::GetItems() const
{
    return Items;
}

bool UDAInventoryComponent::HasItem(const FName& RowName) const
{
    return Items.Contains(RowName);
}

uint32 UDAInventoryComponent::GetCountByRowName(const FName& RowName) const
{
    if (HasItem(RowName))
    {
        return Items[RowName];
    }
    return 0;
}

bool UDAInventoryComponent::RemoveItem(const FName& RowName, const uint32 Count)
{
    if (!Items.Contains(RowName)) return false;
    if (Items[RowName] < Count) return false;

    Items[RowName] -= Count;

    if (Items[RowName] == 0)
    {
        Items.Remove(RowName);
    }
    OnInventoryChangedEvent.Broadcast();
    OnRemoveItemEvent.Broadcast(RowName, Count);
    return true;
}

FOnInventoryChanged& UDAInventoryComponent::OnInventoryChanged()
{
    return OnInventoryChangedEvent;
}

FOnAddedItem& UDAInventoryComponent::OnAddedItem()
{
    return OnAddedItemEvent;
}

FOnRemoveItem& UDAInventoryComponent::OnRemoveItem()
{
    return OnRemoveItemEvent;
}
