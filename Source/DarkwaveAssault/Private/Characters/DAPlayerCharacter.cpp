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

    // Initialize interaction system with current camera
    check(InteractComponent);
    InteractComponent->Start(CameraComponent);

    // Restore player state from GameInstance, when player click "Load game" in game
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
    // -- Camera setup --

    // Spring arm for third-person camera
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    check(CameraBoom);
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = CameraBoomLenghtDefault;
    CameraBoom->SocketOffset = FVector(0.f, 40.f, 65.f);
    CameraBoom->bUsePawnControlRotation = true;

    // Camera component
    CameraComponent = CreateDefaultSubobject<UDACameraComponent>(TEXT("CameraComponent"));
    check(CameraComponent);
    CameraComponent->bUsePawnControlRotation = false;
    CameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

    // -- Interaction system --

    InteractComponent = CreateDefaultSubobject<UDAInteractComponent>(TEXT("InteractComponent"));
    check(InteractComponent);

    // Bind interaction events
    InteractComponent->OnEntered.AddUObject(this, &ThisClass::OnEnteredInteractingActor);
    InteractComponent->OnLeft.AddUObject(this, &ThisClass::OnLeftInteractingActor);

    // -- Aiming system --

    AimingComponent = CreateDefaultSubobject<UDAAimingComponent>(TEXT("AimingComponent"));

    // -- Equipment system --

    // Gun scene component where gun will be attached
    GunEquipmentSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("GunEquipmentSceneComponent"));
    check(GunEquipmentSceneComponent);
    GunEquipmentSceneComponent->SetupAttachment(GetMesh());

    // Gun equipment logic
    GunEquipmentCompnonent = CreateDefaultSubobject<UDAGunEquipmentComponent>(TEXT("GunEquipmentCompnonent"));
    check(GunEquipmentCompnonent);
    GunEquipmentCompnonent->SetEquippedSceneComponent(GunEquipmentSceneComponent);

    // Scene component for usable items (medkits, etc.)
    UsableEquipmentSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("UsableEquipmentSceneComponent"));
    check(UsableEquipmentSceneComponent);
    UsableEquipmentSceneComponent->SetupAttachment(GetMesh());

    // Medicine equipment logic
    MedicineEquipmentComponent =
        CreateDefaultSubobject<UDAMedicineEquipmentComponent>(TEXT("MedicineEquipmentComponent"));
    check(MedicineEquipmentComponent);
    MedicineEquipmentComponent->SetEquippedSceneComponent(UsableEquipmentSceneComponent);

    // Register all equipment components
    AllEquipmentComponents.Add(GunEquipmentCompnonent);
    AllEquipmentComponents.Add(MedicineEquipmentComponent);

    // -- Character movement settings --

    bUseControllerRotationYaw = false;
    check(GetCharacterMovement());
    GetCharacterMovement()->bUseControllerDesiredRotation = true;
}

void ADAPlayerCharacter::UnEquipAllItems()
{
    for (UDAEquipmentComponent* Component : AllEquipmentComponents)
    {
        Component->UnEquip();
    }
}

bool ADAPlayerCharacter::SetOrientRotationToMovement(bool InCharacterOrientRotationToMovement)
{
    CharacterOrientRotationToMovement = InCharacterOrientRotationToMovement;

    check(GetCharacterMovement());
    GetCharacterMovement()->bOrientRotationToMovement = CharacterOrientRotationToMovement;

    return CharacterOrientRotationToMovement;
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

    // Validate all input actions
    check(MovementAction);
    check(CrouchAction);
    check(LookingAction);
    check(SprintingAction);
    check(InteractAction);
    check(AimAction);
    check(FireAction);
    check(ReloadAction);
    check(HealAction);

    // Enhanced Input component
    UEnhancedInputComponent* EnchancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
    check(EnchancedInputComponent);

    // -- Movement & camera --
    EnchancedInputComponent->BindAction(MovementAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
    EnchancedInputComponent->BindAction(LookingAction, ETriggerEvent::Triggered, this, &ThisClass::Look);

    // -- Crouch --
    EnchancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &ThisClass::CrouchPressed);
    EnchancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Completed, this, &ThisClass::CrouchReleased);

    // -- Sprint --
    EnchancedInputComponent->BindAction(SprintingAction, ETriggerEvent::Started, this, &ThisClass::StartSprinting);
    EnchancedInputComponent->BindAction(SprintingAction, ETriggerEvent::Completed, this, &ThisClass::StopSprinting);

    // -- Interaction --
    EnchancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &ThisClass::Interact);

    // -- Aiming --
    EnchancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &ThisClass::StartAim);
    EnchancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &ThisClass::StopAim);

    // -- Weapon --
    EnchancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, GunEquipmentCompnonent,
                                        &UDAGunEquipmentComponent::Fire);
    EnchancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, GunEquipmentCompnonent,
                                        &UDAGunEquipmentComponent::StopFire);
    EnchancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Triggered, GunEquipmentCompnonent,
                                        &UDAGunEquipmentComponent::Reload);

    // -- Healing --
    EnchancedInputComponent->BindAction(HealAction, ETriggerEvent::Started, MedicineEquipmentComponent,
                                        &UDAMedicineEquipmentComponent::StartUse);
    EnchancedInputComponent->BindAction(HealAction, ETriggerEvent::Completed, MedicineEquipmentComponent,
                                        &UDAMedicineEquipmentComponent::StopUse);
}

void ADAPlayerCharacter::Move(const FInputActionValue& ActionValue)
{
    // Get 2D movement input (X = right/left, Y = forward/backward)
    FVector2D Input = ActionValue.Get<FVector2D>();

    if (Controller && !FMath::IsNearlyZero(Input.SizeSquared()))
    {
        const FRotator ControlRotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, ControlRotation.Yaw, 0);

        // Calculate movement directions based on camera yaw
        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        // Apply movement input
        AddMovementInput(ForwardDirection, Input.Y);
        AddMovementInput(RightDirection, Input.X);

        // Disable character rotation towards direction while the character is moving but not running
        if (!bIsRunning)
        {
            SetOrientRotationToMovement(false);
        }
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
    // Get 2D look input (mouse or right stick)
    // X = yaw (left/right), Y = pitch (up/down)
    const FVector2D Look = ActionValue.Get<FVector2D>();

    // Apply vertical camera rotation
    AddControllerPitchInput(Look.Y);

    // Apply horizontal camera rotation
    AddControllerYawInput(Look.X);

    // Enable character rotation towards direction while the character is moving but not running
    if (GetVelocity().Size() <= 0.001f && !bIsRunning && !AimingComponent->IsAiming())
    {
        SetOrientRotationToMovement(true);
    }
}

void ADAPlayerCharacter::Heal(const float InHeal)
{
    // Apply healing to the character
    HealthComponent->AddHealth(InHeal);
}

UDAMedicineEquipmentComponent* ADAPlayerCharacter::GetMedicineEquipmentComponent()
{
    return MedicineEquipmentComponent;
}

float ADAPlayerCharacter::GetMaxHealth() const
{
    // Maximum possible Player character health value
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

    SetMovementType(EDAMovementType::Walking);
}

void ADAPlayerCharacter::StartSprinting()
{
    // Sprinting is not allowed while crouched
    if (!GetMovementComponent()->IsCrouching())
    {
        // Let character rotate in the direction of movement while sprinting
        SetOrientRotationToMovement(true);

        // Stop aim when character running
        StopAim();

        // Switch movement state to sprinting
        SetMovementType(EDAMovementType::Sprinting);

        bIsRunning = true;
    }
}

void ADAPlayerCharacter::StopSprinting()
{
    // Disable character rotation towards direction
    SetOrientRotationToMovement(false);

    // Return to normal walking state
    SetMovementType(EDAMovementType::Walking);

    bIsRunning = false;
}

void ADAPlayerCharacter::Interact()
{
    check(InteractComponent);
    // Get current interactable actor
    IDAInteract* Interact = Cast<IDAInteract>(InteractComponent->GetInteractingActor());
    if (Interact)
    {
        Interact->Interact(this);
    }
}

void ADAPlayerCharacter::StartAim()
{
    if (!bIsRunning)
    {
        check(AimingComponent);
        // Enable aiming state
        AimingComponent->SetAim(true);

        check(CameraBoom);
        // Move camera closer for aim mode
        CameraBoom->TargetArmLength = CameraBoomLenghtAim;

        // Let character rotate in the direction of movement
        SetOrientRotationToMovement(false);
    }
}

void ADAPlayerCharacter::StopAim()
{
    check(AimingComponent);
    // Disable aiming state
    AimingComponent->SetAim(false);

    check(CameraBoom);
    // Restore default camera distance
    CameraBoom->TargetArmLength = CameraBoomLenghtDefault;
}
