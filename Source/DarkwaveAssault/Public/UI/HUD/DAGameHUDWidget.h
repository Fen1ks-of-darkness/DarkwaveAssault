// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/HUD/DAHUDWidget.h"
#include "DAGameHUDWidget.generated.h"

class UDAHealthWidget;
class UDAInventoryWidget;
class UDAInventoryHotBarWidget;
class UDAPlayerInventoryStrategy;
class UDAPauseWidget;
class UDAAmmoWidget;
class ADAWeapon;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAGameHUDWidget final : public UDAHUDWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidget))
    UDAHealthWidget* HealthWidget;

    UPROPERTY(meta = (BindWidget))
    UDAInventoryWidget* PlayerInventoryWidget;

    UPROPERTY(meta = (BindWidget))
    UDAInventoryHotBarWidget* PlayerInventoryHotbarWidget;

    UPROPERTY(meta = (BindWidget))
    UDAPauseWidget* PauseWidget;

    UPROPERTY(meta = (BindWidget))
    UDAAmmoWidget* AmmoWidget;

    virtual void NativeConstruct() override;
    void OnWeaponEquipped(ADAWeapon* InWeapon);
    void UnEquippedWeaponEvent();

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    TSubclassOf<UDAPlayerInventoryStrategy> PlayerInventoryStrategyClass;

    UPROPERTY()
    ADAWeapon* CurrentGun;
};
