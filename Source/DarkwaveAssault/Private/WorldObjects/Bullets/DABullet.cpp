// Copyright Epic Games, Inc. All Rights Reserved.

#include "WorldObjects/Bullets/DABullet.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

ADABullet::ADABullet() : Super()
{
    StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
    SetRootComponent(StaticMeshComponent);
    StaticMeshComponent->bReturnMaterialOnMove = true;

    SetActorEnableCollision(false);

    ProjectileMovementComponent =
        CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
    ProjectileMovementComponent->SetAutoActivate(false);
    ProjectileMovementComponent->bRotationFollowsVelocity = true;
}

void ADABullet::Fire()
{
    check(StaticMeshComponent);
    check(ProjectileMovementComponent);

    SetActorEnableCollision(true);
    StaticMeshComponent->SetNotifyRigidBodyCollision(true);

    StaticMeshComponent->OnComponentHit.AddDynamic(this, &ThisClass::OnHit);
    ProjectileMovementComponent->SetVelocityInLocalSpace(FVector::ForwardVector * Speed);
    ProjectileMovementComponent->Activate();
}

void ADABullet::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
                      FVector NormalImpulse, const FHitResult& Hit)
{
    check(OtherActor);
    check(ProjectileMovementComponent);

    AController* InstigatorController = GetInstigatorController();
    APawn* InstigatorPawn = Cast<APawn>(GetInstigator());

    if (StaticMeshComponent)
    {
        ProjectileMovementComponent->Deactivate();
        StaticMeshComponent->SetNotifyRigidBodyCollision(false);
        UGameplayStatics::ApplyDamage(OtherActor, DamageAmount, InstigatorController, InstigatorPawn, nullptr);
        UGameplayStatics::PlaySoundAtLocation(this, HitSound, Hit.Location);

        const UPhysicalMaterial* PhysicalMaterial = Hit.PhysMaterial.Get();
        UParticleSystem* Particle =
            Particles.Contains(PhysicalMaterial) ? Particles[PhysicalMaterial] : DefaultParticle;
        const FRotator ParticleRotation = FRotationMatrix::MakeFromZ(Hit.Normal).Rotator();

        UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), Particle, Hit.Location, ParticleRotation);
    }

    Destroy();
}

void ADABullet::SetDamageAmount(const float InDamageAmount)
{
    check(InDamageAmount >= 0);
    DamageAmount = InDamageAmount;
}