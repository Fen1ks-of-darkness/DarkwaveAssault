// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Ammo/DAAmmoWidget.h"
#include "Components/TextBlock.h"
#include "WorldObjects/Weapons/DAGun.h"

void UDAAmmoWidget::NativePreConstruct()
{
    Super::NativePreConstruct();

    APawn* PlayerPawn = GetOwningPlayerPawn();
}

void UDAAmmoWidget::SetWeapon(ADAWeapon* InWeapon)
{
    Weapon = InWeapon;
    check(Weapon);
    Weapon->OnMagazineAmmoEvent().AddUObject(this, &ThisClass::AmmoCountUpdate);

    AmmoCountUpdate();
}

void UDAAmmoWidget::AmmoCountUpdate()
{
    check(Weapon);
    int32 Current = Weapon->CurrentAmmoInMagazine;
    int32 Max = Weapon->MagazineSize;

    CurrentAmmo->SetText(FText::AsNumber(Current));
    WeaponMagazineSize->SetText(FText::AsNumber(Max));
}
