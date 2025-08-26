// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Animations/DAPawnAnimInstance.h"
#include "Characters/Components/DAAimingComponent.h"
#include "Characters/Interfaces/DAAiming.h"
#include "Characters/Interfaces/DAEquipment.h"
#include "Characters/Interfaces/DAMovement.h"
#include "Core/Interfaces/DAInventory.h"
#include "DAPlayerCharacterAnimInstance.generated.h"

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAPlayerCharacterAnimInstance final : public UDAPawnAnimInstance
{
    GENERATED_BODY()

public:
    virtual void NativeInitializeAnimation() override;
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    bool bIsCrouching = false;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    bool bIsAiming = false;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    bool bHasGun = false;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    bool bIsEquipped = false;

    UPROPERTY()
    APawn* PlayerCharacter;

    IDAMovement* Movement;
    IDAAiming* Aim;
    IDAEquipment* Equipment;
};
