// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/Animations/Notifies/DAAIAttackHitAnimNotify.h"
#include "Characters/Components/AI/DAAttackComponent.h"

void UDAAIAttackHitAnimNotify::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
    check(MeshComp);
    AActor* NotifyOwner = MeshComp->GetOwner();
    check(NotifyOwner);

    if (NotifyOwner->GetInstigatorController())
    {
        UDAAttackComponent* AttackComponent =
            NotifyOwner->GetInstigatorController()->GetComponentByClass<UDAAttackComponent>();

        AttackComponent->ApplyDamage();
    }
}
