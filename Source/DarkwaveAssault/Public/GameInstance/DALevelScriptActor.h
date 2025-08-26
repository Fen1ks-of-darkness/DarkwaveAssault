// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/LevelScriptActor.h"
#include "DALevelScriptActor.generated.h"

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADALevelScriptActor final : public ALevelScriptActor
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
    void TestDelay() const;
};
