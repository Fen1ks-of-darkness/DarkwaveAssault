// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

enum class EDAItemType : uint8;
class UDataTable;
class UStaticMesh;
struct FDAItemInfo;

class DARKWAVEASSAULT_API FDAItemHelper final
{
public:
    static const UDataTable* GetDataTable();
    static FDAItemInfo* GetInfo(const FName& RowName);
    static FText GetName(const FName& RowName);
    static EDAItemType GetType(const FName& RowName);
    static UStaticMesh* GetStaticMesh(const FName& RowName);
    static USkeletalMesh* GetSkeletalMesh(const FName& RowName);
    static TSubclassOf<UAnimInstance> GetAnimInstanceClass(const FName& RowName);
    static float GetDamage(const FName& RowName);
    static float GetHealthHeal(const FName& RowName);
    static float GetAmmoNeedForReload(const FName& RowName);
};
