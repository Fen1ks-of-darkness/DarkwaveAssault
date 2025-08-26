// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/DACharacterMovementComponent.h"

float UDACharacterMovementComponent::GetMaxSpeed() const
{
    check(Speeds.Contains(MovementType));
    return Speeds[MovementType];
}

void UDACharacterMovementComponent::SetMovementType(const EDAMovementType& InMovementType)
{
    MovementType = InMovementType;
}

void UDACharacterMovementComponent::SetCanMove()
{
    bCanMove = true;
}

void UDACharacterMovementComponent::ResetCanMove()
{
    bCanMove = false;
}

bool UDACharacterMovementComponent::CanMove() const
{
    return bCanMove;
}

bool UDACharacterMovementComponent::IsCrouch() const
{
    return IsCrouching();
}