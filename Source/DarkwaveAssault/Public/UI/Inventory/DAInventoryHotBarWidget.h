// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/DAUserWidget.h"
#include "DAInventoryHotBarWidget.generated.h"

class IDAInventory;
class UDAInventoryStrategy;
class UDAInventorySlotWidget;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAInventoryHotBarWidget final : public UDAUserWidget
{
    GENERATED_BODY()

public:
    void SetInventory(IDAInventory* InInventory);

protected:
    UPROPERTY(meta = (BindWidget))
    UPanelWidget* PanelWidget;

    virtual void Update() override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    TSubclassOf<UDAInventorySlotWidget> InventorySlotWidgetClass;

    IDAInventory* Inventory;

    bool IsEquppied(const FName& RowName);
};
