// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Interfaces/DAEquipment.h"
#include "Core/BaseTypes/DAActorComponent.h"
#include "DAEquipmentComponent.generated.h"

class USceneComponent;

UCLASS(Abstract)
class DARKWAVEASSAULT_API UDAEquipmentComponent : public UDAActorComponent, public IDAEquipment
{
    GENERATED_BODY()

public:
    virtual void ToggleEquip(const FName& RowName) override;
    virtual bool IsEquipped() override;
    virtual FName GetEquippedItemRowName() const override;
    void SetEquippedSceneComponent(USceneComponent* InEquippedSceneComponent);
    AActor* GetEquippedActor() const;
    virtual void UnEquip();

protected:
    virtual void Equip(const FName& RowName);
    void AttachActorToSceneComponent(USceneComponent* InEquippedSceneComponent = nullptr) const;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings")
    TSubclassOf<AActor> EquippedActorClass;

    UPROPERTY()
    USceneComponent* EquippedSceneComponent;

    UPROPERTY()
    TMap<FName, AActor*> CachedWeapons;

    UPROPERTY()
    AActor* EquippedActor;

    FName EquippedItemRowName;
};
