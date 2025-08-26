// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Components/AI/DAAIComponent.h"
#include "DAAttackComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnLoseSight)

class UAnimMontage;

UCLASS()
class DARKWAVEASSAULT_API UDAAttackComponent final : public UDAAIComponent
{
    GENERATED_BODY()

public:
    virtual void Start(AAIController* InAIController) override;
    virtual void Stop() override;
    void SetTargetActor(AActor* InTargetActor);
    void ApplyDamage();

    bool bIsInstigatorDead = false;

    FOnLoseSight OnLoseSight;

protected:
    float GetDistanceToTarget() const;

private:
    UPROPERTY()
    AActor* TargetActor;

    UPROPERTY(EditDefaultsOnly, Category = "Settings", meta = (ClampMin = "20", UIMin = "20"))
    float AttackRange = 150.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings", meta = (ClampMin = "10", UIMin = "10"))
    float LoseSightDistance = 1250.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings", meta = (ClampMin = "1", UIMin = "1"))
    float DamageAmount = 25.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Animations")
    UAnimMontage* AttackAnimMontage;

    FTimerHandle TimerHandle;

    float TimerTick = 0.2f;
    bool bTargetLost = false;

    void GoAttackPawn();
    void Attack();
    void ResetStart();
    float GetLoseSightDistance() const;
};
