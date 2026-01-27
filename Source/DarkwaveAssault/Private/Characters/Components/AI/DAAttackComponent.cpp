// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/AI/DAAttackComponent.h"
#include "AIController.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Math/Vector.h"
#include "Characters/Interfaces/DAHealth.h"
#include "Core/Helpers/DAHelperFunctions.h"

void UDAAttackComponent::Start(AAIController* InAIController)
{
    Super::Start(InAIController);

    GetWorldTimerManager().SetTimer(TimerHandle, this, &ThisClass::GoAttackPawn, TimerTick, true, 0.0f);
}

void UDAAttackComponent::Stop()
{
    Super::Stop();

    GetWorldTimerManager().ClearTimer(TimerHandle);
}

void UDAAttackComponent::SetTargetActor(AActor* InTargetActor)
{
    TargetActor = InTargetActor;
}

void UDAAttackComponent::GoAttackPawn()
{
    check(TargetActor);

    APawn* ControlledPawn = AIController->GetPawn();
    IDAHealth* TargetHealth = FDAHelperFunctions::GetComponentByInterface<IDAHealth>(TargetActor);
    IDAHealth* ControlledPawnHealth = FDAHelperFunctions::GetComponentByInterface<IDAHealth>(ControlledPawn);

    check(ControlledPawn);

    if (TargetHealth->IsDead())
    {
        if (!bTargetLost)
        {
            bTargetLost = true;
            OnLoseSight.Broadcast();
        }
        Stop();
        return;
    }
    if (ControlledPawnHealth->IsDead())
    {
        bIsInstigatorDead = true;
        return;
    }

    if (ControlledPawn->GetDistanceTo(TargetActor) < GetLoseSightDistance())
    {
        if (GetDistanceToTarget() > AttackRange)
        {
            AIController->MoveToActor(TargetActor);
        }
        else
        {
            Attack();
        }
    }
    else
    {
        OnLoseSight.Broadcast();
        bTargetLost = true;
    }
}

float UDAAttackComponent::GetDistanceToTarget() const
{
    APawn* ControlledPawn = AIController->GetPawn();
    return FVector::Dist(ControlledPawn->GetActorLocation(), TargetActor->GetActorLocation());
}

float UDAAttackComponent::GetLoseSightDistance() const
{
    return LoseSightDistance;
}

void UDAAttackComponent::Attack()
{
    if (bIsInstigatorDead)
    {
        return;
    }

    APawn* ControlledPawn = AIController->GetPawn();
    USkeletalMeshComponent* SkeletalMesh = ControlledPawn->FindComponentByClass<USkeletalMeshComponent>();
    UAnimInstance* AnimInstance = SkeletalMesh->GetAnimInstance();

    check(ControlledPawn);
    check(SkeletalMesh);
    check(AnimInstance);

    if (!AnimInstance->Montage_IsPlaying(AttackAnimMontage))
    {
        AnimInstance->Montage_Play(AttackAnimMontage);

        float MontageDuration = AttackAnimMontage->GetPlayLength();
        AIController->StopMovement();

        check(MontageDuration);
        GetWorldTimerManager().SetTimer(TimerHandle, this, &ThisClass::ResetStart, MontageDuration, false);
    }
}

void UDAAttackComponent::ApplyDamage()
{
    APawn* ControlledPawn = AIController->GetPawn();
    AController* InstigatorController = ControlledPawn->GetController();

    check(InstigatorController);
    check(ControlledPawn);

    if (GetDistanceToTarget() < AttackRange)
    {
        UGameplayStatics::ApplyDamage(TargetActor, DamageAmount, InstigatorController, ControlledPawn, nullptr);
    }
    return;
}

void UDAAttackComponent::ResetStart()
{
    Start(AIController);
}
