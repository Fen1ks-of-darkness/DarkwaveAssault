// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/HUD/DAGameHUDWidget.h"
#include "Characters/Components/DAHealthComponent.h"
#include "Characters/Components/Equipments/DAGunEquipmentComponent.h"
#include "Characters/Interfaces/DAHUDPlayerController.h"
#include "Core/Helpers/DAHelperFunctions.h"
#include "Core/Interfaces/DAInventory.h"
#include "UI/Ammo/DAAmmoWidget.h"
#include "UI/Health/DAHealthWidget.h"
#include "UI/Inventory/DAInventoryHotBarWidget.h"
#include "UI/Inventory/DAInventoryWidget.h"
#include "UI/Inventory/Strategies/DAPlayerInventoryStrategy.h"
#include "UI/Pause/DAPauseWidget.h"
#include "WorldObjects/Weapons/DAWeapon.h"

void UDAGameHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    APawn* Pawn = GetOwningPlayerPawn();
    if (!Pawn)
    {
        Hide();
        return;
    }

    check(HealthWidget);
    check(PlayerInventoryStrategyClass);
    check(PlayerInventoryWidget);
    check(PlayerInventoryHotbarWidget);

    UDAHealthComponent* HealthComponent = Pawn->FindComponentByClass<UDAHealthComponent>();
    HealthWidget->SetHealthComponent(HealthComponent);

    IDAInventory* PlayerInventory = FDAHelperFunctions::GetComponentByInterface<IDAInventory>(GetOwningPlayerPawn());
    check(PlayerInventory);
    PlayerInventoryWidget->SetInventory(PlayerInventory);
    PlayerInventoryHotbarWidget->SetInventory(PlayerInventory);

    UDAPlayerInventoryStrategy* PlayerInventoryStrategy =
        NewObject<UDAPlayerInventoryStrategy>(this, PlayerInventoryStrategyClass);
    PlayerInventoryStrategy->SetPlayer(GetOwningPlayerPawn());
    PlayerInventoryWidget->SetStrategy(PlayerInventoryStrategy);

    PlayerInventoryWidget->Hide();

    IDAHUDPlayerController* HUDPlayerController = Cast<IDAHUDPlayerController>(GetOwningPlayer());
    check(HUDPlayerController);
    HUDPlayerController->OnToggleInventoryWidget().AddUObject(PlayerInventoryWidget, &ThisClass::Toggle);
    HUDPlayerController->OnTogglePauseWidget().AddUObject(PauseWidget, &ThisClass::Toggle);

    UDAGunEquipmentComponent* GunEquipment = Pawn->FindComponentByClass<UDAGunEquipmentComponent>();
    GunEquipment->OnEquippedWeaponChanged().AddUObject(this, &ThisClass::OnWeaponEquipped);
    GunEquipment->OnUnEquippedWeapon().AddUObject(this, &ThisClass::UnEquippedWeaponEvent);

    AmmoWidget->Hide();
    PauseWidget->Hide();
}

void UDAGameHUDWidget::OnWeaponEquipped(ADAWeapon* InWeapon)
{
    AmmoWidget->Show();
    AmmoWidget->SetWeapon(InWeapon);
}

void UDAGameHUDWidget::UnEquippedWeaponEvent()
{
    AmmoWidget->Hide();
}