// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/DAPlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"
#include "Characters/Components/Camera/DACameraComponent.h"
#include "Characters/Components/DAAimingComponent.h"
#include "Characters/Components/DAHealthComponent.h"
#include "Characters/Components/DAInteractComponent.h"
#include "Characters/Components/Equipments/DAEquipmentComponent.h"
#include "Characters/Components/Equipments/DAGunEquipmentComponent.h"
#include "Characters/Components/Equipments/DAMedicineEquipmentComponent.h"
#include "Core/Components/DAInventoryComponent.h"
#include "Core/Interfaces/DAInteract.h"
#include "GameInstance/DAGameInstance.h"

void ADAPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    check(InteractComponent);
    InteractComponent->Start(CameraComponent);

    if (UDAGameInstance* GameInstance = Cast<UDAGameInstance>(UGameplayStatics::GetGameInstance(this)))
    {
        if (GameInstance->bShouldRestorePlayer)
        {
            SetActorLocation(GameInstance->LoadPlayerLocation);
            SetActorRotation(GameInstance->LoadPlayerRotation);
            HealthComponent->SetCurrentHealth(GameInstance->LoadPlayerHealth);
            GameInstance->bShouldRestorePlayer = false;
        }
    }
}

ADAPlayerCharacter::ADAPlayerCharacter(const FObjectInitializer& ObjInit) : Super(ObjInit)
{
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    check(CameraBoom);
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = CameraBoomLenghtDefault;
    CameraBoom->SocketOffset = FVector(0.f, 40.f, 65.f);
    CameraBoom->bUsePawnControlRotation = true;

    CameraComponent = CreateDefaultSubobject<UDACameraComponent>(TEXT("CameraComponent"));
    check(CameraComponent);
    CameraComponent->bUsePawnControlRotation = false;
    CameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

    InteractComponent = CreateDefaultSubobject<UDAInteractComponent>(TEXT("InteractComponent"));
    check(InteractComponent);
    InteractComponent->OnEntered.AddUObject(this, &ThisClass::OnEnteredInteractingActor);
    InteractComponent->OnLeft.AddUObject(this, &ThisClass::OnLeftInteractingActor);

    AimingComponent = CreateDefaultSubobject<UDAAimingComponent>(TEXT("AimingComponent"));

    EquipmentComponent = CreateDefaultSubobject<UDAEquipmentComponent>(TEXT("EquipmentComponent"));

    GunEquipmentSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("GunEquipmentSceneComponent"));
    check(GunEquipmentSceneComponent);
    GunEquipmentSceneComponent->SetupAttachment(GetMesh());

    GunEquipmentCompnonent = CreateDefaultSubobject<UDAGunEquipmentComponent>(TEXT("GunEquipmentCompnonent"));
    check(GunEquipmentCompnonent);
    GunEquipmentCompnonent->SetEquippedSceneComponent(GunEquipmentSceneComponent);

    UsableEquipmentSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("UsableEquipmentSceneComponent"));
    check(UsableEquipmentSceneComponent);
    UsableEquipmentSceneComponent->SetupAttachment(GetMesh());

    MedicineEquipmentComponent =
        CreateDefaultSubobject<UDAMedicineEquipmentComponent>(TEXT("MedicineEquipmentComponent"));
    check(MedicineEquipmentComponent);
    MedicineEquipmentComponent->SetEquippedSceneComponent(UsableEquipmentSceneComponent);

    AllEquipmentComponents.Add(GunEquipmentCompnonent);
    AllEquipmentComponents.Add(MedicineEquipmentComponent);

    bUseControllerRotationYaw = false;
    check(GetCharacterMovement());
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->bUseControllerDesiredRotation = true;
}

void ADAPlayerCharacter::UnEquipAllItems()
{
    for (UDAEquipmentComponent* Component : AllEquipmentComponents)
    {
        Component->UnEquip();
    }
}

void ADAPlayerCharacter::OnEnteredInteractingActor(AActor* InteractingActor)
{
    IDAInteract* Interact = Cast<IDAInteract>(InteractingActor);
    if (Interact)
    {
        Interact->OnEnter();
    }
}

void ADAPlayerCharacter::OnLeftInteractingActor(AActor* InteractingActor)
{
    IDAInteract* Interact = Cast<IDAInteract>(InteractingActor);
    if (Interact)
    {
        Interact->OnLeave();
    }
}

void ADAPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    check(MovementAction);
    check(CrouchAction);
    check(LookingAction);
    check(SprintingAction);
    check(InteractAction);
    check(AimAction);
    check(FireAction);
    check(ReloadAction);
    check(HealAction);

    UEnhancedInputComponent* EnchancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
    check(EnchancedInputComponent);
    EnchancedInputComponent->BindAction(MovementAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
    EnchancedInputComponent->BindAction(LookingAction, ETriggerEvent::Triggered, this, &ThisClass::Look);
    EnchancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &ThisClass::CrouchPressed);
    EnchancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Completed, this, &ThisClass::CrouchReleased);
    EnchancedInputComponent->BindAction(SprintingAction, ETriggerEvent::Started, this, &ThisClass::StartSprinting);
    EnchancedInputComponent->BindAction(SprintingAction, ETriggerEvent::Completed, this, &ThisClass::StopSprinting);
    EnchancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &ThisClass::Interact);
    EnchancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &ThisClass::StartAim);
    EnchancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &ThisClass::StopAim);
    EnchancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, GunEquipmentCompnonent,
                                        &UDAGunEquipmentComponent::Fire);
    EnchancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, GunEquipmentCompnonent,
                                        &UDAGunEquipmentComponent::StopFire);
    EnchancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Triggered, GunEquipmentCompnonent,
                                        &UDAGunEquipmentComponent::Reload);
    EnchancedInputComponent->BindAction(HealAction, ETriggerEvent::Started, MedicineEquipmentComponent,
                                        &UDAMedicineEquipmentComponent::StartUse);
    EnchancedInputComponent->BindAction(HealAction, ETriggerEvent::Completed, MedicineEquipmentComponent,
                                        &UDAMedicineEquipmentComponent::StopUse);
}

void ADAPlayerCharacter::Move(const FInputActionValue& ActionValue)
{

    FVector2D Input = ActionValue.Get<FVector2D>();

    if (Controller && !FMath::IsNearlyZero(Input.SizeSquared()))
    {
        const FRotator ControlRotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, ControlRotation.Yaw, 0);

        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        AddMovementInput(ForwardDirection, Input.Y);
        AddMovementInput(RightDirection, Input.X);
    }
}

void ADAPlayerCharacter::SetMovementType(const EDAMovementType& MovementType)
{
    IDAMovement* Movement = Cast<IDAMovement>(GetCharacterMovement());
    check(Movement);
    Movement->SetMovementType(MovementType);
}

void ADAPlayerCharacter::Look(const FInputActionValue& ActionValue)
{
    if (!FMath::IsNearlyZero(ActionValue.GetMagnitude()))
    {
        AddControllerPitchInput(ActionValue[1]);
        AddControllerYawInput(ActionValue[0]);
    }
}

void ADAPlayerCharacter::AddControllerPitchInput(const float value)
{
    Super::AddControllerPitchInput(value);
}

void ADAPlayerCharacter::AddControllerYawInput(const float value)
{
    Super::AddControllerYawInput(value);
}

void ADAPlayerCharacter::Heal(const float InHeal)
{
    HealthComponent->AddHealth(InHeal);
}

UDAMedicineEquipmentComponent* ADAPlayerCharacter::GetMedicineEquipmentComponent()
{
    return MedicineEquipmentComponent;
}

float ADAPlayerCharacter::GetMaxHealth() const
{
    return HealthComponent->GetMaxHealth();
}

float ADAPlayerCharacter::GetCurrentHealth() const
{
    return HealthComponent->GetCurrentHealth();
}

void ADAPlayerCharacter::CrouchPressed(const FInputActionInstance& Instance)
{
    Super::Crouch();

    SetMovementType(EDAMovementType::Crouch);
}

void ADAPlayerCharacter::CrouchReleased(const FInputActionInstance& Instance)
{
    Super::UnCrouch();

    SetMovementType(EDAMovementType::Running);
}

void ADAPlayerCharacter::StartSprinting()
{
    if (!bIsCrouched)
    {
        SetMovementType(EDAMovementType::Sprinting);
    }
}

void ADAPlayerCharacter::StopSprinting()
{
    SetMovementType(EDAMovementType::Running);
}

void ADAPlayerCharacter::Interact()
{
    check(InteractComponent);
    IDAInteract* Interact = Cast<IDAInteract>(InteractComponent->GetInteractingActor());
    if (Interact)
    {
        Interact->Interact(this);
    }
}

void ADAPlayerCharacter::StartAim()
{
    check(AimingComponent);
    AimingComponent->SetAim(true);

    check(CameraBoom);
    CameraBoom->TargetArmLength = CameraBoomLenghtZoom;
}

void ADAPlayerCharacter::StopAim()
{
    check(AimingComponent);
    AimingComponent->SetAim(false);

    check(CameraBoom);
    CameraBoom->TargetArmLength = CameraBoomLenghtDefault;
}
