// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/AI/DAAIComponent.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "Characters/Interfaces/DAMovement.h"
#include "Core/Helpers/DAHelperFunctions.h"

void UDAAIComponent::Start(AAIController* InAIController)
{
    AIController = InAIController;
}

void UDAAIComponent::Stop()
{
    check(AIController);
    AIController->StopMovement();
}

void UDAAIComponent::OnMoveCompleted(const bool bIsSuccess)
{
}

void UDAAIComponent::SetMovementType(const EDAMovementType& MovementType) const
{
    IDAMovement* Movement = FDAHelperFunctions::GetComponentByInterface<IDAMovement>(GetControlledPawn());
    check(Movement);
    Movement->SetMovementType(MovementType);
}

void UDAAIComponent::MoveToLocation(const FVector& Location) const
{
    check(AIController);
    AIController->MoveToLocation(Location);
}

AActor* UDAAIComponent::GetControlledPawn() const
{
    check(AIController);
    return AIController->GetPawn();
}

FVector UDAAIComponent::GetRandomPointInNavigableRadius(const FVector& Origin, const float Radius) const
{
    const UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
    FNavLocation ResultLocation;
    check(NavSys);
    NavSys->GetRandomPointInNavigableRadius(Origin, Radius, ResultLocation);

    return ResultLocation.Location;
}
