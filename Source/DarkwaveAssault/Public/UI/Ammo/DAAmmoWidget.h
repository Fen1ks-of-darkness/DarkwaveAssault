// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/DAUserWidget.h"
#include "DAAmmoWidget.generated.h"

class UTextBlock;
class ADAWeapon;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAAmmoWidget final : public UDAUserWidget
{
    GENERATED_BODY()

public:
    void AmmoCountUpdate();
    void SetWeapon(ADAWeapon* InWeapon);

protected:
    UPROPERTY(meta = (BindWidget))
    UTextBlock* CurrentAmmo;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* Slash;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* WeaponMagazineSize;

    virtual void NativePreConstruct() override;

private:
    UPROPERTY()
    ADAWeapon* Weapon;
};
