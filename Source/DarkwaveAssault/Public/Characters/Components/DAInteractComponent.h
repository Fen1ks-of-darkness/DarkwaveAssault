// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Core/BaseTypes/DAActorComponent.h"
#include "DAInteractComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnEntered, AActor*);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnLeft, AActor*);

UCLASS()
class DARKWAVEASSAULT_API UDAInteractComponent final : public UDAActorComponent
{
    GENERATED_BODY()

public:
    FOnEntered OnEntered;
    FOnLeft OnLeft;

    void Start(USceneComponent* InSceneComponent);
    AActor* GetInteractingActor() const;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings", meta = (ClampMin = "0", UIMin = "0", units = "Seconds"))
    float TimerTickRate = 0.2f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings", meta = (ClampMin = "0", UIMin = "0", units = "Centimeters"))
    float Radius = 10.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings", meta = (ClampMin = "0", UIMin = "0", units = "Centimeters"))
    float Distance = 275.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    TEnumAsByte<ETraceTypeQuery> TraceTypeQuery;

    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    TEnumAsByte<EDrawDebugTrace::Type> DrawDebugType;

    UPROPERTY()
    USceneComponent* SceneComponent;

    UPROPERTY()
    AActor* InteractingActor;

    FTimerHandle TimerHandle;

    void InteractingTick();
};
