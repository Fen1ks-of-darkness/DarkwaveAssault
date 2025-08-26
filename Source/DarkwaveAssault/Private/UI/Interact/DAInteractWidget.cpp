// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Interact/DAInteractWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"
#include "InputMappingContext.h"
#include "Core/Helpers/DAHelperFunctions.h"
#include "Core/Settings/DAGameSettings.h"

void UDAInteractWidget::NativePreConstruct()
{
    Super::NativePreConstruct();

    if (InteractKeyTextBlock)
    {
        const UDAGameSettings* GameSettings = GetDefault<UDAGameSettings>();
        check(GameSettings);
        const UInputMappingContext* InputMappingContext = GameSettings->InputMappingContext.LoadSynchronous();
        InteractKeyTextBlock->SetText(FDAHelperFunctions::GetDisplayNameByAction(InputMappingContext, InteractAction));
    }
}

void UDAInteractWidget::SetObjectThumbnail(UTexture2D* Thumbnail)
{
    if (ObjectTextureThumbnail)
    {
        ObjectTextureThumbnail->SetBrushFromTexture(Thumbnail);
    }
}
