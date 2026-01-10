// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Characters/Interfaces/DAMovement.h"
#include "DACharacterMovementComponent.generated.h"

UCLASS()
class DARKWAVEASSAULT_API UDACharacterMovementComponent final : public UCharacterMovementComponent, public IDAMovement
{
    GENERATED_BODY()
public:
    virtual void SetMovementType(const EDAMovementType& InMovementType) override;
    virtual void SetCanMove() override;
    virtual void ResetCanMove() override;
    virtual float GetMaxSpeed() const override;
    virtual bool CanMove() const override;
    virtual bool IsCrouch() const override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    TMap<EDAMovementType, float> Speeds{
        {EDAMovementType::AIWalking, 100.0f},
        {EDAMovementType::Walking, 300.0f},
        {EDAMovementType::Sprinting, 400.0f},
        {EDAMovementType::Crouch, 150.0f}
    };

    EDAMovementType MovementType = EDAMovementType::Walking;
    bool bCanMove = true;
};
