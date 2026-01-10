// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DAMovement.generated.h"

UENUM(BlueprintType)
enum class EDAMovementType : uint8
{
    AIWalking,
    Walking,
    Sprinting,
    Crouch
};

UINTERFACE(MinimalAPI)
class UDAMovement : public UInterface
{
    GENERATED_BODY()
};

class DARKWAVEASSAULT_API IDAMovement
{
    GENERATED_BODY()

public:
    virtual void SetMovementType(const EDAMovementType& InMovementType) = 0;
    virtual bool IsCrouch() const = 0;
    virtual void SetCanMove() = 0;
    virtual void ResetCanMove() = 0;
    virtual bool CanMove() const = 0;
};
