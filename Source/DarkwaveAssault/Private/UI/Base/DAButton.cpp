// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Base/DAButton.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

FOnButtonClickedEvent& UDAButton::OnClicked() const
{
    check(Button);
    return Button->OnClicked;
}

void UDAButton::NativePreConstruct()
{
    Super::NativePreConstruct();

    check(TextBlock);
    TextBlock->SetText(TextButton);
}
