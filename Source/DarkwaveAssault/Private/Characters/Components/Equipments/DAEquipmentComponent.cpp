// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/Equipments/DAEquipmentComponent.h"
#include "Characters/Interfaces/DAPlayerPawn.h"
#include "Core/Interfaces/DARowName.h"

void UDAEquipmentComponent::ToggleEquip(const FName& RowName)
{
    const bool bIsNeedEquip = !RowName.IsEqual(EquippedItemRowName);
    if (IDAPlayerPawn* PlayerPawn = Cast<IDAPlayerPawn>(GetOwner()))
    {
        PlayerPawn->UnEquipAllItems();
    }
    UnEquip();
    if (bIsNeedEquip)
    {
        Equip(RowName);
    }
}

void UDAEquipmentComponent::UnEquip()
{
    if (IsValid(EquippedActor))
    {
        EquippedActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
        EquippedActor->Destroy();
        EquippedActor->SetActorHiddenInGame(true);
        EquippedActor->SetLifeSpan(0.1f);
        EquippedActor = nullptr;
    }

    EquippedItemRowName = NAME_None;
}

void UDAEquipmentComponent::Equip(const FName& RowName)
{
    check(GetWorld());
    EquippedActor = GetWorld()->SpawnActorDeferred<AActor>(EquippedActorClass, FTransform::Identity, GetOwner(),
                                                           nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

    if (EquippedActor)
    {
        EquippedActor->FinishSpawning(FTransform::Identity);
        AttachActorToSceneComponent();
        IDARowName* ItemRowName = Cast<IDARowName>(EquippedActor);
        check(ItemRowName);
        ItemRowName->SetRowName(RowName);
        EquippedItemRowName = RowName;
    }
}

void UDAEquipmentComponent::AttachActorToSceneComponent(USceneComponent* InEquippedSceneComponent) const
{
    if (EquippedActor)
    {
        const FAttachmentTransformRules AttachmentRules = FAttachmentTransformRules::SnapToTargetIncludingScale;
        EquippedActor->AttachToComponent(InEquippedSceneComponent ? InEquippedSceneComponent : EquippedSceneComponent,
                                         AttachmentRules);
    }
}

FName UDAEquipmentComponent::GetEquippedItemRowName() const
{
    return EquippedItemRowName;
}

void UDAEquipmentComponent::SetEquippedSceneComponent(USceneComponent* InEquippedSceneComponent)
{
    EquippedSceneComponent = InEquippedSceneComponent;
}

bool UDAEquipmentComponent::IsEquipped()
{
    return !EquippedItemRowName.IsNone();
}

AActor* UDAEquipmentComponent::GetEquippedActor() const
{
    return EquippedActor;
}
