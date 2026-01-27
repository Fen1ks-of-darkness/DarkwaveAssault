// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/Interfaces/DAFightingWeapon.h"
#include "Core/Interfaces/DARowName.h"
#include "WorldObjects/DAWorldObjects.h"
#include "DAWeapon.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnMagazineAmmo);

class ADABullet;
class IDAInventory;
class UDAAimingComponent;

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADAWeapon : public ADAWorldObjects, public IDARowName, public IDAFightingWeapon
{
    GENERATED_BODY()

public:
    UPROPERTY(EditDefaultsOnly, Category = "Settings|Magazine")
    int32 MagazineSize = 30;

    UPROPERTY(BlueprintReadWrite, Category = "Settings|Magazine")
    int32 CurrentAmmoInMagazine = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Settings")
    USkeletalMeshComponent* SkeletalMeshComponent;

    UPROPERTY()
    UDAAimingComponent* AimingComponent;

    ADAWeapon();
    virtual void SetRowName(const FName& InRowName) override;
    virtual FName GetRowName() const override;
    virtual void Fire() override;
    virtual void Reload() override;
    virtual void StartFire() override;
    virtual void StopFire() override;

    FOnMagazineAmmo& OnMagazineAmmoEvent();

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Settings|Main")
    TSubclassOf<ADABullet> GunBulletClass;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Bullet")
    FName GunBulletSocketName;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Particles")
    UParticleSystem* WeaponParticle;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Particles")
    FRotator RotateParticle;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Particles")
    FVector LocateParticle;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Bullet")
    FName GunBulletRowName;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Settings|Recoil")
    float RecoilMulti = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Settings|Recoil")
    float SideRecoilMulti = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Settings|Recoil")
    float KickbackMulti = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Settings|Recoil")
    float KicksideMulti = 0.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Settings|Recoil")
    float KickupMulti = 0.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Sounds")
    USoundBase* FireSound;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Sounds")
    USoundBase* ReloadSound;

    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    float FireRate = 0.1f;

    UPROPERTY()
    ADABullet* Bullet;

    virtual void BeginPlay() override;

    FTimerHandle TimerHandle;
    FOnMagazineAmmo OnMagazineAmmo;

private:
    FName RowName;
    IDAInventory* InventoryOwner;
};
