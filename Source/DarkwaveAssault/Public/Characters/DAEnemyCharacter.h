// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/DACharacter.h"
#include "DAEnemyCharacter.generated.h"

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADAEnemyCharacter final : public ADACharacter
{
    GENERATED_BODY()

public:
    explicit ADAEnemyCharacter(const FObjectInitializer& ObjInit);
};
