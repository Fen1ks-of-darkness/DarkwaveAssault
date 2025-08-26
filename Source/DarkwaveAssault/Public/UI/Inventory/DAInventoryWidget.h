// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/DAUserWidget.h"
#include "DAInventoryWidget.generated.h"

class IDAInventory;
class IDAEquipment;
class UPanelWidget;
class UDAInventorySlotWidget;
class UDAInventoryStrategy;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAInventoryWidget final : public UDAUserWidget
{
    GENERATED_BODY()

public:
    void SetInventory(IDAInventory* InInventory);
    void SetStrategy(UDAInventoryStrategy* InStrategy);

protected:
    UPROPERTY(meta = (BindWidget))
    UPanelWidget* PanelWidget;

    virtual void Update() override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    TSubclassOf<UDAInventorySlotWidget> InventorySlotWidgetClass;

    UPROPERTY()
    UDAInventoryStrategy* Strategy;

    TArray<IDAEquipment*> Equipments;
    IDAInventory* Inventory;

    bool IsEquppied(const FName& RowName);
    void InventorySlotClicked(const FName& RowName);
};
