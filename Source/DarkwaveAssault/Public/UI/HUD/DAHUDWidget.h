// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/DAUserWidget.h"
#include "DAHUDWidget.generated.h"

class UDALoadingScreenWidget;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAHUDWidget : public UDAUserWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidget))
    UDALoadingScreenWidget* LoadingScreenWidget;

    virtual void NativeConstruct() override;
};
