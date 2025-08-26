// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/DAUserWidget.h"
#include "DAHealthWidget.generated.h"

class UProgressBar;
class UDAHealthComponent;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAHealthWidget final : public UDAUserWidget
{
    GENERATED_BODY()

public:
    void SetHealthComponent(UDAHealthComponent* InHealthComponent);

protected:
    UPROPERTY()
    UDAHealthComponent* HealthComponent;

    virtual void NativePreConstruct() override;
    void HealthBarUpdate();

private:
    UPROPERTY(meta = (BindWidget))
    UProgressBar* HealthProgressBar;
};
