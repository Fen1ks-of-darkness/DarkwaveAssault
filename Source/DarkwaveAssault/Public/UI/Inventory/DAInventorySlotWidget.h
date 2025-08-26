// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/DAUserWidget.h"
#include "DAInventorySlotWidget.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnInventorySlotClicked, const FName&);

class UButton;
class UImage;
class UTextBlock;

struct FDAItemSlot
{
    FName RowName;
    uint32 Count;
    bool bIsActive;
};

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAInventorySlotWidget : public UDAUserWidget
{
    GENERATED_BODY()

public:
    FOnInventorySlotClicked OnInventorySlotClicked;
    virtual void NativeConstruct() override;
    void SetItem(const FDAItemSlot& InItemSlot);

protected:
    UPROPERTY(meta = (BindWidget))
    UButton* InventorySlotButton;

    UPROPERTY(meta = (BindWidget))
    UImage* Thumbnail;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* ItemName;

    UFUNCTION(BlueprintPure)
    bool IsActive() const;

private:
    UFUNCTION()
    void InventorySlotClicked();

    FDAItemSlot ItemSlot;

    FText GetItemNameText(const FText& Name) const;
};
