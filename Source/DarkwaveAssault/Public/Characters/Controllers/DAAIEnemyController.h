// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "DAAIEnemyController.generated.h"

class UDAAIComponent;
class UDAPatrolComponent;
class UDAAttackComponent;

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADAAIEnemyController final : public AAIController
{
    GENERATED_BODY()

public:
    ADAAIEnemyController();

    virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;

protected:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UAIPerceptionComponent* AIPerceptionComponent;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UDAPatrolComponent* PatrolAIComponent;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UDAAttackComponent* AttackComponent;

    virtual void OnPossess(APawn* InPawn) override;

private:
    UFUNCTION()
    void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

    UPROPERTY()
    UDAAIComponent* CurrentAIComponent;

    void StartAIComponent(UDAAIComponent* AIComponent);
    void OnLoseSight();
};
