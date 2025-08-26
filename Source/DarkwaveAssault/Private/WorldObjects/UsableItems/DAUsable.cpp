// Copyright Epic Games, Inc. All Rights Reserved.

#include "WorldObjects/UsableItems/DAUsable.h"
#include "Core/Helpers/DAItemHelper.h"

ADAUsable::ADAUsable() : Super()
{
    SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
    SetRootComponent(SkeletalMeshComponent);
    SetActorEnableCollision(false);
}

void ADAUsable::SetRowName(const FName& InRowName)
{
    check(SkeletalMeshComponent);
    RowName = InRowName;
    SkeletalMeshComponent->SetSkeletalMesh(FDAItemHelper::GetSkeletalMesh(RowName));
}

FName ADAUsable::GetRowName() const
{
    return RowName;
}
