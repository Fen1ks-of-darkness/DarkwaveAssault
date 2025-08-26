// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Characters/Interfaces/DAMovement.h"
#include "DACharacter.generated.h"

class UDAHealthComponent;
class UDAInventoryComponent;

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADACharacter : public ACharacter
{
    GENERATED_BODY()

public:
    explicit ADACharacter(const FObjectInitializer& ObjInit);

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Components")
    UDAHealthComponent* HealthComponent;

    UPROPERTY(EditDefaultsOnly, Category = "Components")
    UDAInventoryComponent* InventoryComponent;

    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator,
                             AActor* DamageCauser) override;

    void Dead();

    bool CanMove() const;
};
