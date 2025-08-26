// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Controllers/DAAIEnemyController.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Characters/Components/AI/DAAIComponent.h"
#include "Characters/Components/AI/DAAttackComponent.h"
#include "Characters/Components/AI/DAPatrolComponent.h"
#include "Characters/Interfaces/DAHealth.h"
#include "Characters/Interfaces/DAPlayerPawn.h"
#include "Core/Helpers/DAHelperFunctions.h"

ADAAIEnemyController::ADAAIEnemyController() : Super()
{
    PatrolAIComponent = CreateDefaultSubobject<UDAPatrolComponent>(TEXT("PatrolAIComponent"));

    AttackComponent = CreateDefaultSubobject<UDAAttackComponent>(TEXT("AttackComponent"));
    check(AttackComponent);
    AttackComponent->OnLoseSight.AddUObject(this, &ThisClass::OnLoseSight);

    UAISenseConfig_Sight* SightSense = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
    SightSense->DetectionByAffiliation.bDetectNeutrals = true;

    AIPerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComponent"));
    check(AIPerceptionComponent);
    AIPerceptionComponent->ConfigureSense(*SightSense);
    AIPerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ThisClass::OnTargetPerceptionUpdated);
}

void ADAAIEnemyController::OnLoseSight()
{
    StartAIComponent(PatrolAIComponent);
}

void ADAAIEnemyController::StartAIComponent(UDAAIComponent* AIComponent)
{
    check(AIComponent);
    if (CurrentAIComponent != AIComponent)
    {
        if (CurrentAIComponent)
        {
            CurrentAIComponent->Stop();
        }
        CurrentAIComponent = AIComponent;
        CurrentAIComponent->Start(this);
    }
}

void ADAAIEnemyController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
    Super::OnMoveCompleted(RequestID, Result);

    check(CurrentAIComponent);
    CurrentAIComponent->OnMoveCompleted(Result.IsSuccess());
}

void ADAAIEnemyController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    check(InPawn);
    check(PatrolAIComponent);

    PatrolAIComponent->SetStartLocation(InPawn->GetActorLocation());
    StartAIComponent(PatrolAIComponent);
}

void ADAAIEnemyController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
    if (Cast<IDAPlayerPawn>(Actor))
    {
        IDAHealth* Health = FDAHelperFunctions::GetComponentByInterface<IDAHealth>(Actor);
        if (Health->IsDead())
        {
            return;
        }
        AttackComponent->SetTargetActor(Actor);
        StartAIComponent(AttackComponent);
    }
}
