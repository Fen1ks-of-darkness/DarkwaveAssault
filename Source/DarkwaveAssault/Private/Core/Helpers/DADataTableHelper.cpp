// Copyright Epic Games, Inc. All Rights Reserved.

#include "Core/Helpers/DADataTableHelper.h"

const FString FDADataTableHelper::ContextString(TEXT("DataTable"));

TArray<FName> FDADataTableHelper::GetRowsName(const UDataTable* DataTable)
{
    check(DataTable);
    return DataTable->GetRowNames();
}

bool FDADataTableHelper::RowExists(const UDataTable* DataTable, const FName& RowName)
{
    check(DataTable);
    return DataTable->GetRowNames().Contains(RowName);
}