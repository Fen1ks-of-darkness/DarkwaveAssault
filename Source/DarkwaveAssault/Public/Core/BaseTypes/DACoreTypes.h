// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "DACoreTypes.generated.h"

UENUM(BlueprintType)
enum class EDAItemType : uint8
{
    Other = 0,
    Weapon,
    Medicine,
    Gun
};

UENUM(BlueprintType)
enum class EDAInventoryType : uint8
{
    Other,
    InventoryHotbarItem
};

USTRUCT(BlueprintType)
struct DARKWAVEASSAULT_API FDAItemInfo : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly)
    FText Name;

    UPROPERTY(EditDefaultsOnly)
    EDAItemType ItemType = EDAItemType::Other;

    UPROPERTY(EditDefaultsOnly)
    EDAInventoryType InventoryType = EDAInventoryType::Other;

    UPROPERTY(EditDefaultsOnly)
    UTexture2D* Thumbnail = nullptr;

    UPROPERTY(EditDefaultsOnly)
    UStaticMesh* StaticMesh = nullptr;

    UPROPERTY(EditDefaultsOnly)
    USkeletalMesh* SkeletalMesh = nullptr;

    UPROPERTY(EditDefaultsOnly)
    TSubclassOf<UAnimInstance> AnimInstanceClass;

    UPROPERTY(EditDefaultsOnly, meta = (ClampMin = "0", UIMin = "0"))
    float Damage = 0.0f;

    UPROPERTY(EditDefaultsOnly, meta = (ClampMin = "0", UIMin = "0"))
    float HealthHeal = 0.0f;

    UPROPERTY(EditDefaultsOnly, meta = (ClampMin = "0", UIMin = "0"))
    float AmmoNeedForReload = 0.0f;
};
