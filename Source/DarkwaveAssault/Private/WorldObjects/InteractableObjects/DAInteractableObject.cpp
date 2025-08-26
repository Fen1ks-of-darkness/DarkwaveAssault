// Copyright Epic Games, Inc. All Rights Reserved.

#include "WorldObjects/InteractableObjects/DAInteractableObject.h"
#include "Core/Components/DAInteractWidgetComponent.h"

void ADAInteractableObject::BeginPlay()
{
    Super::BeginPlay();

    check(InteractWidgetComponent);
    InteractWidgetComponent->SetObjectThumbnail(GetObjectThumbnail());
}

ADAInteractableObject::ADAInteractableObject()
{
    StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent"));
    SetRootComponent(StaticMeshComponent);

    InteractWidgetComponent = CreateDefaultSubobject<UDAInteractWidgetComponent>(TEXT("InteractWidgetComponent"));
    check(InteractWidgetComponent);
    InteractWidgetComponent->SetupAttachment(StaticMeshComponent);
}

void ADAInteractableObject::Interact(AActor* OtherActor)
{
    if (CanInteract())
    {
        DoInteract(OtherActor);
    }
}

UTexture2D* ADAInteractableObject::GetObjectThumbnail()
{
    return ObjectThumbnail;
}

bool ADAInteractableObject::CanInteract() const
{
    return true;
}

void ADAInteractableObject::OnEnter()
{
    if (CanInteract())
    {
        check(InteractWidgetComponent);
        InteractWidgetComponent->SetVisibility(true);
    }
}

void ADAInteractableObject::OnLeave()
{
    if (CanInteract())
    {
        check(InteractWidgetComponent);
        InteractWidgetComponent->SetVisibility(false);
    }
}

void ADAInteractableObject::DoInteract(AActor* OtherActor)
{
}
