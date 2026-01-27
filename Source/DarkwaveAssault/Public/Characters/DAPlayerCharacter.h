// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Characters/DACharacter.h"
#include "Characters/Interfaces/DAPlayerPawn.h"
#include "DAPlayerCharacter.generated.h"

class UInputAction;
class UDACameraComponent;
class UDAInteractComponent;
class UDAAimingComponent;
class UDAEquipmentComponent;
class UDAGunEquipmentComponent;
class UDAMedicineEquipmentComponent;
class USpringArmComponent;
struct FInputActionInstance;
struct FInputActionValue;

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADAPlayerCharacter final : public ADACharacter, public IDAPlayerPawn
{
    GENERATED_BODY()

public:
    ADAPlayerCharacter(const FObjectInitializer& ObjInit);
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Heal(const float InHeal) override;
    virtual UDAMedicineEquipmentComponent* GetMedicineEquipmentComponent() override;
    virtual float GetMaxHealth() const override;
    virtual float GetCurrentHealth() const override;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
    UDACameraComponent* CameraComponent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
    USpringArmComponent* CameraBoom;

    UPROPERTY(EditDefaultsOnly, Category = "Components")
    UDAInteractComponent* InteractComponent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
    UDAAimingComponent* AimingComponent;

    UPROPERTY(EditDefaultsOnly, Category = "Components")
    UDAEquipmentComponent* EquipmentComponent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
    UDAGunEquipmentComponent* GunEquipmentCompnonent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
    USceneComponent* GunEquipmentSceneComponent;

    UPROPERTY(EditDefaultsOnly, Category = "Components")
    UDAMedicineEquipmentComponent* MedicineEquipmentComponent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
    USceneComponent* UsableEquipmentSceneComponent;

    UPROPERTY()
    TArray<UDAEquipmentComponent*> AllEquipmentComponents;

    UPROPERTY()
    bool CharacterOrientRotationToMovement;

    UFUNCTION()
    virtual void UnEquipAllItems() override;

    virtual void BeginPlay() override;

    bool SetOrientRotationToMovement(bool InCharacterOrientRotationToMovement);

    bool bIsRunning = false;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Settings|Input")
    UInputAction* MovementAction;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Input")
    UInputAction* LookingAction;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Input")
    UInputAction* CrouchAction;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Input")
    UInputAction* SprintingAction;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Input")
    UInputAction* InteractAction;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Input")
    UInputAction* AimAction;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Input")
    UInputAction* FireAction;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Input")
    UInputAction* ReloadAction;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Input")
    UInputAction* HealAction;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Camera")
    float CameraBoomLenghtDefault = 175.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Settings|Camera")
    float CameraBoomLenghtAim = 45.0f;

    void OnEnteredInteractingActor(AActor* InteractingActor);
    void OnLeftInteractingActor(AActor* InteractingActor);
    void Move(const FInputActionValue& value);
    void Look(const FInputActionValue& value);
    void CrouchPressed(const FInputActionInstance& Instance);
    void CrouchReleased(const FInputActionInstance& Instance);
    void StartSprinting();
    void StopSprinting();
    void SetMovementType(const EDAMovementType& MovementType);
    void Interact();
    void StartAim();
    void StopAim();
};
