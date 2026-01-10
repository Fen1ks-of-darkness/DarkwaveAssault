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
    UPROPERTY(VisibleAnywhere, Category = "Settings")
    USkeletalMeshComponent* SkeletalMeshComponent;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Main")
    TSubclassOf<ADABullet> GunBulletClass;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Bullet")
    FName GunBulletSocketName;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Bullet")
    FName GunBulletRowName;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Sounds")
    USoundBase* FireSound;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Sounds")
    USoundBase* ReloadSound;

    UPROPERTY()
    ADABullet* Bullet;

    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    float FireRate = 0.1f;

    virtual void BeginPlay() override;

    FTimerHandle TimerHandle;
    FOnMagazineAmmo OnMagazineAmmo;

private:
    FName RowName;
    IDAInventory* InventoryOwner;
};
