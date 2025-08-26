// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/Components/DAInteractWidgetComponent.h"
#include "Core/Interfaces/DAInteractData.h"

void UDAInteractWidgetComponent::BeginPlay()
{
    Super::BeginPlay();

    UpdateWidgetObjectData();
}

void UDAInteractWidgetComponent::SetObjectThumbnail(UTexture2D* InObjectThumbnail)
{
    ObjectThumbnail = InObjectThumbnail;
    UpdateWidgetObjectData();
}

UDAInteractWidgetComponent::UDAInteractWidgetComponent() : Super()
{
    SetWidgetSpace(EWidgetSpace::Screen);
    SetDrawAtDesiredSize(true);
    SetVisibility(false);
}

void UDAInteractWidgetComponent::UpdateWidgetObjectData() const
{
    IDAInteractData* InteractData = Cast<IDAInteractData>(GetWidget());
    if (InteractData)
    {
        InteractData->SetObjectThumbnail(ObjectThumbnail);
    }
}
