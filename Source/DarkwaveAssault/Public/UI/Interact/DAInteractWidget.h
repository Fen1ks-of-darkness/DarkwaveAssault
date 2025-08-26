// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/Interfaces/DAInteractData.h"
#include "UI/DAUserWidget.h"
#include "DAInteractWidget.generated.h"

class UTexture2D;
class UImage;
class UInputAction;
class UTextBlock;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAInteractWidget final : public UDAUserWidget, public IDAInteractData
{
    GENERATED_BODY()

public:
    virtual void SetObjectThumbnail(UTexture2D* Thumbnail) override;

protected:
    UPROPERTY(meta = (BindWidget))
    UImage* ObjectTextureThumbnail;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* InteractKeyTextBlock;

    virtual void NativePreConstruct() override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    UInputAction* InteractAction;
};
