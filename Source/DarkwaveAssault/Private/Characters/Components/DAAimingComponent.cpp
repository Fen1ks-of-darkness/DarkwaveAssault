// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/DAAimingComponent.h"

void UDAAimingComponent::SetAim(bool InbIsAiming)
{
    bIsAiming = InbIsAiming;
}

bool UDAAimingComponent::IsAiming()
{
    return bIsAiming;
}
