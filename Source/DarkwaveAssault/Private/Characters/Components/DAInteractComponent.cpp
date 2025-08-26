// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/DAInteractComponent.h"

void UDAInteractComponent::Start(USceneComponent* InSceneComponent)
{
    SceneComponent = InSceneComponent;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &ThisClass::InteractingTick, TimerTickRate, true);
}

void UDAInteractComponent::InteractingTick()
{
    check(SceneComponent);
    const FVector StartLocation = SceneComponent->GetComponentLocation();
    const FVector EndLocation = StartLocation + SceneComponent->GetForwardVector() * Distance;

    FHitResult OutHit;
    UKismetSystemLibrary::SphereTraceSingle(this, StartLocation, EndLocation, Radius, TraceTypeQuery, false,
                                            TArray<AActor*>(), EDrawDebugTrace::Type::None, OutHit, true);

    if (OutHit.GetActor() != InteractingActor)
    {
        OnLeft.Broadcast(InteractingActor);
        InteractingActor = OutHit.GetActor();
        OnEntered.Broadcast(InteractingActor);
    }
}

AActor* UDAInteractComponent::GetInteractingActor() const
{
    return InteractingActor;
}
