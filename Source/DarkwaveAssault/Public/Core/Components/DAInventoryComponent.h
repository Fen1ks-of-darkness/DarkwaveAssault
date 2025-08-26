// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/BaseTypes/DAActorComponent.h"
#include "Core/Interfaces/DAInventory.h"
#include "DAInventoryComponent.generated.h"

UCLASS()
class DARKWAVEASSAULT_API UDAInventoryComponent final : public UDAActorComponent, public IDAInventory
{
    GENERATED_BODY()

public:
    virtual void AddItem(const FName& RowName, const uint32 Count = 1) override;
    virtual const TMap<FName, uint32>& GetItems() const override;
    virtual bool HasItem(const FName& RowName) const override;
    virtual uint32 GetCountByRowName(const FName& RowName) const override;
    virtual bool RemoveItem(const FName& RowName, const uint32 Count = 1) override;

    virtual FOnInventoryChanged& OnInventoryChanged() override;
    virtual FOnAddedItem& OnAddedItem() override;
    virtual FOnRemoveItem& OnRemoveItem() override;

private:
    TMap<FName, uint32> Items;
    FOnInventoryChanged OnInventoryChangedEvent;
    FOnAddedItem OnAddedItemEvent;
    FOnRemoveItem OnRemoveItemEvent;
};
