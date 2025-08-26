// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "DAInteractWidgetComponent.generated.h"

UCLASS()
class DARKWAVEASSAULT_API UDAInteractWidgetComponent final : public UWidgetComponent
{
    GENERATED_BODY()

public:
    UDAInteractWidgetComponent();

    virtual void BeginPlay() override;
    void SetObjectThumbnail(UTexture2D* InObjectThumbnail);

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    UTexture2D* ObjectThumbnail;

    void UpdateWidgetObjectData() const;
};
