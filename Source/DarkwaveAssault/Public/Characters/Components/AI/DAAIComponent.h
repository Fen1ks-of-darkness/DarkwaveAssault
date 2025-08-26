// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/BaseTypes/DAActorComponent.h"
#include "DAAIComponent.generated.h"

enum class EDAMovementType : uint8;
class AAIController;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAAIComponent : public UDAActorComponent
{
    GENERATED_BODY()

public:
    virtual void Start(AAIController* InAIController);
    virtual void Stop();
    virtual void OnMoveCompleted(const bool bIsSuccess);

protected:
    UPROPERTY()
    AAIController* AIController;

    AActor* GetControlledPawn() const;
    FVector GetRandomPointInNavigableRadius(const FVector& Origin, const float Radius) const;

    void SetMovementType(const EDAMovementType& MovementType) const;
    void MoveToLocation(const FVector& Location) const;
};
