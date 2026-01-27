// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Components/DAHealthComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UDAHealthComponent::BeginPlay()
{
    Super::BeginPlay();

    SetCurrentHealth(MaxHealth);
}

void UDAHealthComponent::SetCurrentHealth(const float InCurrentHealth)
{
    CurrentHealth = FMath::Clamp(InCurrentHealth, 0, MaxHealth);
    OnHealthChanged.Broadcast();
}

void UDAHealthComponent::AddHealth(const float AddHealth)
{
    CurrentHealth = FMath::Clamp(CurrentHealth + AddHealth, 0.0f, MaxHealth);
    OnHealthChanged.Broadcast();
}

void UDAHealthComponent::ReduceHealth(const float ReduceHealth)
{
    if (bIsDead) return;

    CurrentHealth = FMath::Clamp(CurrentHealth - ReduceHealth, 0.0f, MaxHealth);
    OnHealthChanged.Broadcast();

    if (FMath::IsNearlyZero(CurrentHealth))
    {
        bIsDead = true;
        OnDead.Broadcast();
    }
}

float UDAHealthComponent::GetCurrentHealth() const
{
    return CurrentHealth;
}

float UDAHealthComponent::GetMaxHealth() const
{
    return MaxHealth;
}

bool UDAHealthComponent::IsDead()
{
    return bIsDead;
}
