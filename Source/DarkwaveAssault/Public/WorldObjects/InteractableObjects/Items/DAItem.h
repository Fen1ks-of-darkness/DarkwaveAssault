// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Core/Interfaces/DARowName.h"
#include "WorldObjects/InteractableObjects/DAInteractableObject.h"
#include "DAItem.generated.h"

UCLASS(Abstract)
class DARKWAVEASSAULT_API ADAItem : public ADAInteractableObject, public IDARowName
{
    GENERATED_BODY()

public:
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void SetRowName(const FName& InRowName) override;
    virtual FName GetRowName() const override;

protected:
    UPROPERTY(EditAnywhere, Category = "Settings|Multiple")
    bool bIsMultipleItems = false;

    UPROPERTY(EditAnywhere, Category = "Settings|Multiple", meta = (ClampMin = "0", UIMin = "0"))
    float MinRandomItems = 0.0f;

    UPROPERTY(EditAnywhere, Category = "Settings|Multiple")
    float MaxRandomItems = 1.0f;

    virtual FText GetObjectName() const;
    virtual void DoInteract(AActor* OtherActor) override;

private:
    UPROPERTY(EditAnywhere, Category = "Settings")
    FDataTableRowHandle ItemRow;

    void InitMesh();
};
