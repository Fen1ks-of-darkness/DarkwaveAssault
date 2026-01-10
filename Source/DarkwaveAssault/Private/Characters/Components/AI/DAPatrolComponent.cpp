// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/AI/DAPatrolComponent.h"
#include "Characters/Interfaces/DAMovement.h"

void UDAPatrolComponent::Start(AAIController* InAIController)
{
    Super::Start(InAIController);

    SetMovementType(EDAMovementType::AIWalking);
    GetWorldTimerManager().SetTimer(TimerHandle, this, &ThisClass::GoToNextLocation, RandomDelay(), false, 0.3f);
}

float UDAPatrolComponent::RandomDelay() const
{
    return FMath::FRandRange(MinDelayAfterSuccess, MaxDelayAfterSuccess);
}

void UDAPatrolComponent::Stop()
{
    Super::Stop();

    GetWorldTimerManager().ClearTimer(TimerHandle);
}

void UDAPatrolComponent::OnMoveCompleted(const bool bIsSuccess)
{
    Super::OnMoveCompleted(bIsSuccess);

    const float RealDelay = bIsSuccess ? RandomDelay() : DelayAfterFail;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &ThisClass::GoToNextLocation, RealDelay);
}

void UDAPatrolComponent::SetStartLocation(const FVector& InStartLocation)
{
    StartLocation = InStartLocation;
}

void UDAPatrolComponent::GoToNextLocation() const
{
    MoveToLocation(GetRandomPointInNavigableRadius(StartLocation, Radius));
}
