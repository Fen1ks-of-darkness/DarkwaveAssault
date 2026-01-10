// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/DAAimingComponent.h"

void UDAAimingComponent::SetAim(bool InIsAiming)
{
    bIsAiming = InIsAiming;
}

bool UDAAimingComponent::IsAiming()
{
    return bIsAiming;
}
