// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/DAEnemyCharacter.h"
#include "Characters/Components/DACharacterMovementComponent.h"

ADAEnemyCharacter::ADAEnemyCharacter(const FObjectInitializer& ObjInit) : Super(ObjInit)
{
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    bUseControllerRotationYaw = false;

    check(GetCharacterMovement());
    GetCharacterMovement()->bOrientRotationToMovement = true;
}