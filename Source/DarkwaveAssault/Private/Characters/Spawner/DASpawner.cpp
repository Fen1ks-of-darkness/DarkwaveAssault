// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Spawner/DASpawner.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"

void ADASpawner::BeginPlay()
{
    Super::BeginPlay();

    for (uint32 i = 0; i < Count; ++i)
    {
        Spawn();
    }
    GetWorldTimerManager().SetTimer(TimerHandle, this, &ThisClass::CheckActors, TimerRate, true);
}

ADASpawner::ADASpawner()
{
    BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
    check(BoxComponent);
    SetRootComponent(BoxComponent);
    BoxComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ADASpawner::Spawn()
{
    check(GetWorld());
    AActor* Actor = GetWorld()->SpawnActor<AActor>(ActorClass, GetSpawnLocation(), FRotator::ZeroRotator);
    if (Actor)
    {
        Actors.Add(Actor);
    }
    else
    {
        Spawn();
    }
}

FVector ADASpawner::GetSpawnLocation() const
{
    check(BoxComponent);
    const FTransform BoxComponentTransform = {BoxComponent->GetComponentRotation(),
                                              BoxComponent->GetComponentLocation(), FVector::OneVector};
    const FVector RandomPoint =
        UKismetMathLibrary::RandomPointInBoundingBox(FVector::ZeroVector, BoxComponent->GetScaledBoxExtent());
    return UKismetMathLibrary::TransformLocation(BoxComponentTransform, RandomPoint);
}

void ADASpawner::CheckActors()
{
    const uint32 CountActors = Actors.Num();
    for (uint32 i = 0; i < CountActors; ++i)
    {
        if (!IsValid(Actors[i]))
        {
            Actors.RemoveAt(i);
            Spawn();
        }
    }
}
