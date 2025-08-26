// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Animations/DAPlayerCharacterAnimInstance.h"
#include "Characters/Interfaces/DAAiming.h"
#include "Core/Helpers/DAHelperFunctions.h"

void UDAPlayerCharacterAnimInstance::NativeInitializeAnimation()
{
    Super::NativeInitializeAnimation();

    PlayerCharacter = TryGetPawnOwner();

    Aim = FDAHelperFunctions::GetComponentByInterface<IDAAiming>(PlayerCharacter);
    Movement = FDAHelperFunctions::GetComponentByInterface<IDAMovement>(PlayerCharacter);
    Equipment = FDAHelperFunctions::GetComponentByInterface<IDAEquipment>(PlayerCharacter);
}

void UDAPlayerCharacterAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    if (PlayerCharacter)
    {
        if (Movement)
        {
            bIsCrouching = Movement->IsCrouch();
        }

        if (Aim)
        {
            bIsAiming = Aim->IsAiming();
        }

        if (Equipment)
        {
            bIsEquipped = Equipment->IsEquipped();
        }
    }
}