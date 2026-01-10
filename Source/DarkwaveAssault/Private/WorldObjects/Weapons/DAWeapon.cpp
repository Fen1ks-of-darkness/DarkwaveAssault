// Copyright Epic Games, Inc. All Rights Reserved.

#include "WorldObjects/Weapons/DAWeapon.h"
#include "Components/AudioComponent.h"
#include "Characters/Components/DAAimingComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Core/Helpers/DAHelperFunctions.h"
#include "Core/Helpers/DAItemHelper.h"
#include "Core/Interfaces/DAInventory.h"
#include "WorldObjects/Bullets/DABullet.h"

ADAWeapon::ADAWeapon() : Super()
{
    SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
    check(SkeletalMeshComponent);
    SetRootComponent(SkeletalMeshComponent);
    SetActorEnableCollision(false);
}

void ADAWeapon::BeginPlay()
{
    Super::BeginPlay();

    InventoryOwner = FDAHelperFunctions::GetComponentByInterface<IDAInventory>(GetOwner());
}

void ADAWeapon::SetRowName(const FName& InRowName)
{
    check(SkeletalMeshComponent);
    RowName = InRowName;
    SkeletalMeshComponent->SetSkeletalMesh(FDAItemHelper::GetSkeletalMesh(RowName));
    SkeletalMeshComponent->SetAnimInstanceClass(FDAItemHelper::GetAnimInstanceClass(RowName));
}

FName ADAWeapon::GetRowName() const
{
    return RowName;
}

void ADAWeapon::StartFire()
{
    Fire();

    check(GetWorld());
    GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &ThisClass::Fire, FireRate, true);
}

void ADAWeapon::StopFire()
{
    check(GetWorld());
    GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
}

void ADAWeapon::Fire()
{
    AActor* OwnerCharacter = GetOwner();
    AimingComponent = OwnerCharacter->FindComponentByClass<UDAAimingComponent>();

    check(AimingComponent);

    if (!AimingComponent->IsAiming())
    {
        return;
    }

    if (CurrentAmmoInMagazine == 0)
    {
        return;
    }

    check(GetWorld());

    Bullet = GetWorld()->SpawnActor<ADABullet>(GunBulletClass, FVector::ZeroVector, FRotator::ZeroRotator);
    check(Bullet);
    Bullet->SetOwner(GetOwner());
    Bullet->AttachToComponent(SkeletalMeshComponent, FAttachmentTransformRules::SnapToTargetNotIncludingScale,
                              GunBulletSocketName);
    Bullet->SetDamageAmount(FDAItemHelper::GetDamage(GetRowName()));

    if (!IsValid(Bullet)) return;

    Bullet->Fire();

    --CurrentAmmoInMagazine;

    Bullet = nullptr;

    OnMagazineAmmo.Broadcast();

    UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
}

void ADAWeapon::Reload()
{
    check(InventoryOwner);

    int32 AmmoAvailable = InventoryOwner->GetCountByRowName(GunBulletRowName);
    int32 AmmoNeeded = MagazineSize - CurrentAmmoInMagazine;

    int32 AmmoToReload = FMath::Min(AmmoAvailable, AmmoNeeded);
    if (AmmoToReload <= 0) return;

    if (InventoryOwner->RemoveItem(GunBulletRowName, AmmoToReload))
    {
        CurrentAmmoInMagazine += AmmoToReload;
        UGameplayStatics::PlaySoundAtLocation(this, ReloadSound, GetActorLocation());
        OnMagazineAmmo.Broadcast();
    }
}

FOnMagazineAmmo& ADAWeapon::OnMagazineAmmoEvent()
{
    return OnMagazineAmmo;
}
