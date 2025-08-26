// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/DACharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Characters/Components/DACharacterMovementComponent.h"
#include "Characters/Components/DAHealthComponent.h"
#include "Characters/Interfaces/DAMovement.h"
#include "Core/Components/DAInventoryComponent.h"
#include "Core/Helpers/DAHelperFunctions.h"

ADACharacter::ADACharacter(const FObjectInitializer& ObjInit)
    : Super(ObjInit.SetDefaultSubobjectClass<UDACharacterMovementComponent>(CharacterMovementComponentName))
{
    HealthComponent = CreateDefaultSubobject<UDAHealthComponent>(TEXT("HealthComponent"));
    check(HealthComponent);
    HealthComponent->OnDead.AddUObject(this, &ThisClass::Dead);

    InventoryComponent = CreateDefaultSubobject<UDAInventoryComponent>(TEXT("InventoryComponent"));
}

float ADACharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator,
                               AActor* DamageCauser)
{
    check(HealthComponent);
    HealthComponent->ReduceHealth(DamageAmount);
    return DamageAmount;
}

void ADACharacter::Dead()
{
    check(GetCapsuleComponent());
    check(GetMesh());

    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    GetMesh()->SetSimulatePhysics(true);
    GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
}

bool ADACharacter::CanMove() const
{
    IDAMovement* Movement = FDAHelperFunctions::GetComponentByInterface<IDAMovement>(this);
    check(Movement);
    return Movement->CanMove();
}
