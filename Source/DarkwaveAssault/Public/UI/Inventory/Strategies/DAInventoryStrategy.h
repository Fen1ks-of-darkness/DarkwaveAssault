// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "DAInventoryStrategy.generated.h"

UCLASS(Abstract, Blueprintable)
class DARKWAVEASSAULT_API UDAInventoryStrategy : public UObject
{
    GENERATED_BODY()

public:
    virtual void ClickedItem(const FName& RowName) const;
};
