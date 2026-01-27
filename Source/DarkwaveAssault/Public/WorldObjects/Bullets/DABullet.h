// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "WorldObjects/DAWorldObjects.h"
#include "DABullet.generated.h"

class UProjectileMovementComponent;

UCLASS(abstract)
class DARKWAVEASSAULT_API ADABullet : public ADAWorldObjects
{
    GENERATED_BODY()

public:
    ADABullet();
    void Fire();
    void SetDamageAmount(const float InDamageAmount);

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Settings|Components");
    UStaticMeshComponent* StaticMeshComponent;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UProjectileMovementComponent* ProjectileMovementComponent;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Sounds")
    USoundBase* HitSound;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Particles")
    TMap<UPhysicalMaterial*, UParticleSystem*> Particles;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Particles")
    UParticleSystem* DefaultParticle;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Speed",
              meta = (ClampMin = "0", UIMin = "0", Units = "CentimetersPerSecond"))
    float Speed = 25000.0f;

    UFUNCTION()
    void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse,
               const FHitResult& Hit);

    float DamageAmount;
};
