// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Animations/DAPawnAnimInstance.h"
#include "KismetAnimationLibrary.h"

void UDAPawnAnimInstance::NativeInitializeAnimation()
{
    Super::NativeInitializeAnimation();

    Pawn = TryGetPawnOwner();
}

void UDAPawnAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    if (Pawn)
    {
        Speed = Pawn->GetVelocity().Size();
        Direction = UKismetAnimationLibrary::CalculateDirection(Pawn->GetVelocity(), Pawn->GetActorRotation());

        AController* Controller = Pawn->GetController();
        const FRotator ActorRotation = Pawn->GetActorRotation();

        if (Controller)
        {
            const FRotator ControllerRotation = Controller->GetControlRotation();
            const FRotator DeltaRotator = (ControllerRotation - ActorRotation).GetNormalized();

            Yaw = DeltaRotator.Yaw;
            Pitch = DeltaRotator.Pitch;
        }
    }
}
