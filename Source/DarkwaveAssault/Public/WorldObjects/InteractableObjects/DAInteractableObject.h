// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Core/Interfaces/DAInteract.h"
#include "WorldObjects/DAWorldObjects.h"
#include "DAInteractableObject.generated.h"

class UDAInteractWidgetComponent;

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADAInteractableObject : public ADAWorldObjects, public IDAInteract
{
    GENERATED_BODY()

public:
    ADAInteractableObject();

    virtual void Interact(AActor* OtherActor) override;
    virtual void OnEnter() override;
    virtual void OnLeave() override;

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Components");
    UStaticMeshComponent* StaticMeshComponent;

    UPROPERTY(EditDefaultsOnly, Category = "Components");
    UDAInteractWidgetComponent* InteractWidgetComponent;

    UPROPERTY();
    UTexture2D* ObjectThumbnail;

    virtual void BeginPlay() override;
    virtual void DoInteract(AActor* OtherActor);
    virtual bool CanInteract() const;
    virtual UTexture2D* GetObjectThumbnail();
};
