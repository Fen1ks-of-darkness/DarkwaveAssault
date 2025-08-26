// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DASpawner.generated.h"

class UBoxComponent;

UCLASS()
class DARKWAVEASSAULT_API ADASpawner : public AActor
{
    GENERATED_BODY()

public:
    ADASpawner();

protected:
    UPROPERTY(VisibleAnywhere, Category = "Settings");
    UBoxComponent* BoxComponent;

    virtual void BeginPlay() override;

private:
    UPROPERTY(EditAnywhere, Category = "Settings")
    TSubclassOf<AActor> ActorClass;

    UPROPERTY(EditAnywhere, Category = "Settings", meta = (ClampMin = "1", UIMin = "1"))
    uint32 Count = 1;

    UPROPERTY(EditAnywhere, Category = "Settings", meta = (ClampMin = "4", UIMin = "4"))
    float TimerRate = 10.0f;

    UPROPERTY()
    TArray<AActor*> Actors;

    FTimerHandle TimerHandle;

    void Spawn();
    FVector GetSpawnLocation() const;
    void CheckActors();
};
