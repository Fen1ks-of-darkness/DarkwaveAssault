// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DAActorComponent.generated.h"

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAActorComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    FTimerManager& GetWorldTimerManager() const;
};
