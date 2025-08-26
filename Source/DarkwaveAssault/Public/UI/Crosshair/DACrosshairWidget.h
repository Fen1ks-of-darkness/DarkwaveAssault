// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/DAUserWidget.h"
#include "DACrosshairWidget.generated.h"

class USizeBox;
class UBorder;

UCLASS(abstract)
class DARKWAVEASSAULT_API UDACrosshairWidget final : public UDAUserWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidget))
    USizeBox* SizeBox;

    UPROPERTY(meta = (BindWidget))
    UBorder* BorderForCrosshairImage;
};
