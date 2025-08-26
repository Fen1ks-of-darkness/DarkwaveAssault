// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/BaseTypes/DAActorComponent.h"

FTimerManager& UDAActorComponent::GetWorldTimerManager() const
{
    check(GetWorld());
    return GetWorld()->GetTimerManager();
}
