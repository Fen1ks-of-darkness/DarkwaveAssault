// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/Inventory/Strategies/DAInventoryStrategy.h"
#include "DAPlayerInventoryStrategy.generated.h"

enum class EDAItemType : uint8;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAPlayerInventoryStrategy final : public UDAInventoryStrategy
{
    GENERATED_BODY()

public:
    virtual void ClickedItem(const FName& RowName) const override;
    void SetPlayer(AActor* InPlayer);

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    TMap<EDAItemType, TSubclassOf<UActorComponent>> ItemsTypeAndEquipmentClassesMatching;

    UPROPERTY()
    AActor* Player;
};
