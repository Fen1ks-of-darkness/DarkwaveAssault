// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Controllers/DAGamePlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Characters/Interfaces/DAMovement.h"
#include "Core/Helpers/DAHelperFunctions.h"
#include "Core/Settings/DAGameSettings.h"

void ADAGamePlayerController::BeginPlay()
{
    Super::BeginPlay();
    UpdateInputMode();

    UEnhancedInputLocalPlayerSubsystem* EnhancedInput =
        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
    if (EnhancedInput)
    {
        EnhancedInput->ClearAllMappings();

        const UDAGameSettings* GameSettings = GetDefault<UDAGameSettings>();
        check(GameSettings);
        EnhancedInput->AddMappingContext(GameSettings->InputMappingContext.LoadSynchronous(), 0);
    }
}

void ADAGamePlayerController::ContinueGame()
{
    TogglePauseWidget();
}

void ADAGamePlayerController::TogglePauseWidget()
{
    bIsPauseShown = !bIsPauseShown;
    SetPause(bIsPauseShown);
    UpdateInputMode();
    OnTogglePauseWidgetEvent.Broadcast();
}

void ADAGamePlayerController::UpdateInputMode()
{
    bShowMouseCursor = bIsInventoryShown || bIsPauseShown;
    if (bShowMouseCursor)
    {
        SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
    }
    else
    {
        SetInputMode(FInputModeGameOnly());
    }
}

void ADAGamePlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    check(InventoryAction);

    UEnhancedInputComponent* EnchancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
    check(EnchancedInputComponent);
    EnchancedInputComponent->BindAction(InventoryAction, ETriggerEvent::Started, this,
                                        &ThisClass::ToggleInventoryWidget);
    EnchancedInputComponent->BindAction(PauseAction, ETriggerEvent::Started, this, &ThisClass::TogglePauseWidget);
}

void ADAGamePlayerController::ToggleInventoryWidget()
{
    bIsInventoryShown = !bIsInventoryShown;
    IDAMovement* Movement = FDAHelperFunctions::GetComponentByInterface<IDAMovement>(GetPawn());
    check(Movement);
    bIsInventoryShown ? Movement->ResetCanMove() : Movement->SetCanMove();
    if (bIsInventoryShown)
    {
        SetIgnoreMoveInput(true);
        SetIgnoreLookInput(true);
    }
    else
    {
        SetIgnoreMoveInput(false);
        SetIgnoreLookInput(false);
    }
    UpdateInputMode();
    OnToggleInventoryWidgetEvent.Broadcast();
}

FOnToggleWidget& ADAGamePlayerController::OnToggleInventoryWidget()
{
    return OnToggleInventoryWidgetEvent;
}

FOnToggleWidget& ADAGamePlayerController::OnTogglePauseWidget()
{
    return OnTogglePauseWidgetEvent;
}
