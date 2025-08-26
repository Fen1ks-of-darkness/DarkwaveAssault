// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "DAPawnAnimInstance.generated.h"

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAPawnAnimInstance : public UAnimInstance
{
    GENERATED_BODY()
public:
    virtual void NativeInitializeAnimation() override;
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    float Speed = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    float Direction = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    float Yaw = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    float Pitch = 0.0f;

private:
    UPROPERTY()
    APawn* Pawn;
};
