// Copyright Epic Games, Inc. All Rights Reserved.

#include "WorldObjects/InteractableObjects/Items/DAItem.h"
#include "Core/BaseTypes/DACoreTypes.h"
#include "Core/Helpers/DAHelperFunctions.h"
#include "Core/Helpers/DAItemHelper.h"
#include "Core/Interfaces/DAInventory.h"

void ADAItem::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    ItemRow.DataTable = FDAItemHelper::GetDataTable();
    const FDAItemInfo* ItemThumbnail = ItemRow.DataTable->FindRow<FDAItemInfo>(ItemRow.RowName, TEXT(""));
    if (ItemRow.DataTable && ItemThumbnail)
    {
        ObjectThumbnail = ItemThumbnail->Thumbnail;
    }
    InitMesh();
}

void ADAItem::InitMesh()
{
    if (!ItemRow.RowName.IsNone())
    {
        check(StaticMeshComponent);
        StaticMeshComponent->SetStaticMesh(FDAItemHelper::GetStaticMesh(ItemRow.RowName));
    }
}

void ADAItem::SetRowName(const FName& InRowName)
{
    ItemRow.RowName = InRowName;
    InitMesh();
}

FName ADAItem::GetRowName() const
{
    return ItemRow.RowName;
}

FText ADAItem::GetObjectName() const
{
    return FDAItemHelper::GetName(ItemRow.RowName);
}

void ADAItem::DoInteract(AActor* OtherActor)
{
    Super::DoInteract(OtherActor);

    IDAInventory* Inventory = FDAHelperFunctions::GetComponentByInterface<IDAInventory>(OtherActor);
    if (Inventory)
    {
        bool bIsActorExist = GetActorEnableCollision();
        if (bIsActorExist)
        {
            if (bIsMultipleItems)
            {
                const float RandomItems = FMath::RandRange(MinRandomItems, MaxRandomItems);
                Inventory->AddItem(ItemRow.RowName, RandomItems);
                SetActorEnableCollision(false);
                Destroy();
            }
            else
            {
                Inventory->AddItem(ItemRow.RowName);
                SetActorEnableCollision(false);
                Destroy();
            }
        }
    }
}
