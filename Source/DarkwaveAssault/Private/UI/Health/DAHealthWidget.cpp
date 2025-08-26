// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Health/DAHealthWidget.h"
#include "Components/ProgressBar.h"
#include "Characters/Components/DAHealthComponent.h"

void UDAHealthWidget::NativePreConstruct()
{
    Super::NativeConstruct();

    APawn* PlayerPawn = GetOwningPlayerPawn();
    if (PlayerPawn)
    {
        SetHealthComponent(PlayerPawn->FindComponentByClass<UDAHealthComponent>());
    }
}

void UDAHealthWidget::SetHealthComponent(UDAHealthComponent* InHealthComponent)
{
    HealthComponent = InHealthComponent;

    HealthProgressBar->SetPercent(HealthComponent->MaxHealth);
    HealthComponent->OnHealthChanged.AddUObject(this, &ThisClass::HealthBarUpdate);
}

void UDAHealthWidget::HealthBarUpdate()
{
    float HealthPercent = HealthComponent->CurrentHealth / HealthComponent->MaxHealth;
    HealthProgressBar->SetPercent(HealthPercent);
}
