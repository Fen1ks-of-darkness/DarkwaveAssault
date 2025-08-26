// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/Interfaces/DARowName.h"
#include "WorldObjects/DAWorldObjects.h"
#include "DAUsable.generated.h"

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADAUsable : public ADAWorldObjects, public IDARowName
{
    GENERATED_BODY()

public:
    ADAUsable();
    virtual void SetRowName(const FName& InRowName) override;
    virtual FName GetRowName() const override;

protected:
    UPROPERTY(VisibleAnywhere, Category = "Settings")
    USkeletalMeshComponent* SkeletalMeshComponent;

private:
    FName RowName;
};
