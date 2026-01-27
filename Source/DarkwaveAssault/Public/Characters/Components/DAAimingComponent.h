// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Interfaces/DAAiming.h"
#include "Core/BaseTypes/DAActorComponent.h"
#include "DAAimingComponent.generated.h"

UCLASS()
class DARKWAVEASSAULT_API UDAAimingComponent : public UDAActorComponent, public IDAAiming
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadWrite, Category = "Settings")
    bool bIsAiming = false;

    virtual bool IsAiming() override;
    virtual void SetAim(bool InIsAiming);
};
