// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/Helpers/DAItemHelper.h"
#include "Core/BaseTypes/DACoreTypes.h"
#include "Core/Helpers/DADataTableHelper.h"
#include "Core/Settings/DAGameSettings.h"

const UDataTable* FDAItemHelper::GetDataTable()
{
    const UDAGameSettings* GameSettings = GetDefault<UDAGameSettings>();
    check(GameSettings);
    return GameSettings->ItemsDataTable.LoadSynchronous();
}

FDAItemInfo* FDAItemHelper::GetInfo(const FName& RowName)
{
    return FDADataTableHelper::FindRow<FDAItemInfo>(GetDataTable(), RowName);
}

FText FDAItemHelper::GetName(const FName& RowName)
{
    const FDAItemInfo* ItemInfo = GetInfo(RowName);
    check(ItemInfo);
    return ItemInfo->Name;
}

EDAItemType FDAItemHelper::GetType(const FName& RowName)
{
    const FDAItemInfo* ItemInfo = GetInfo(RowName);
    check(ItemInfo);
    return ItemInfo->ItemType;
}

UStaticMesh* FDAItemHelper::GetStaticMesh(const FName& RowName)
{
    const FDAItemInfo* ItemInfo = GetInfo(RowName);
    check(ItemInfo);
    return ItemInfo->StaticMesh;
}

USkeletalMesh* FDAItemHelper::GetSkeletalMesh(const FName& RowName)
{
    const FDAItemInfo* ItemInfo = GetInfo(RowName);
    check(ItemInfo);
    return ItemInfo->SkeletalMesh;
}

TSubclassOf<UAnimInstance> FDAItemHelper::GetAnimInstanceClass(const FName& RowName)
{
    const FDAItemInfo* ItemInfo = GetInfo(RowName);
    check(ItemInfo);
    return ItemInfo->AnimInstanceClass;
}

float FDAItemHelper::GetDamage(const FName& RowName)
{
    const FDAItemInfo* ItemInfo = GetInfo(RowName);
    check(ItemInfo);
    return ItemInfo->Damage;
}

float FDAItemHelper::GetHealthHeal(const FName& RowName)
{
    const FDAItemInfo* ItemInfo = GetInfo(RowName);
    check(ItemInfo);
    return ItemInfo->HealthHeal;
}

float FDAItemHelper::GetAmmoNeedForReload(const FName& RowName)
{
    const FDAItemInfo* ItemInfo = GetInfo(RowName);
    check(ItemInfo);
    return ItemInfo->AmmoNeedForReload;
}
