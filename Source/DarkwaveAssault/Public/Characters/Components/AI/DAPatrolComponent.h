// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Components/AI/DAAIComponent.h"
#include "DAPatrolComponent.generated.h"

UCLASS()
class DARKWAVEASSAULT_API UDAPatrolComponent : public UDAAIComponent
{
    GENERATED_BODY()

public:
    virtual void Start(AAIController* InAIController) override;
    virtual void Stop() override;
    virtual void OnMoveCompleted(const bool bIsSuccess);
    void SetStartLocation(const FVector& InStartLocation);

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    float Radius = 750.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    float MinDelayAfterSuccess = 5.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    float MaxDelayAfterSuccess = 15.5f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    float DelayAfterFail = 0.5f;

    float RandomDelay() const;

    FTimerHandle TimerHandle;
    FVector StartLocation;

    void GoToNextLocation() const;
};
