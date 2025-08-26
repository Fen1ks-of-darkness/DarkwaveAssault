// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Interfaces/DAHealth.h"
#include "Core/BaseTypes/DAActorComponent.h"
#include "DAHealthComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnHealthChanged)
DECLARE_MULTICAST_DELEGATE(FOnDead)

UCLASS()
class DARKWAVEASSAULT_API UDAHealthComponent final : public UDAActorComponent, public IDAHealth
{
    GENERATED_BODY()

public:
    UPROPERTY(EditDefaultsOnly, Category = "Setting", meta = (ClampMin = "0", UIMin = "0"))
    float MaxHealth = 100.0f;

    float CurrentHealth;

    FOnHealthChanged OnHealthChanged;
    FOnDead OnDead;

    virtual void BeginPlay() override;
    void AddHealth(const float AddHealth);
    void ReduceHealth(const float ReduceHealth);
    float GetCurrentHealth() const;
    float GetMaxHealth() const;
    virtual bool IsDead() override;

    void SetCurrentHealth(const float InCurrentHealth);

private:
    bool bIsDead = false;
};
