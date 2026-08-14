// Copyright 2026 Lumina Interactive. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Templates/SubclassOf.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "LuminaClassSwitchLibrary.generated.h"

/**
 * Runtime helpers backing the "Switch on Blueprint Class" node.
 * Lives in the runtime module so the compiled call survives cooking.
 */
UCLASS()
class LUMINABLUEPRINTUTILS_API ULuminaClassSwitchLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Returns true when the two class references are NOT the same class.
	 * The Switch node keeps testing cases while this returns true, and fires a
	 * case pin when it returns false (i.e. an exact match).
	 */
	UFUNCTION(BlueprintPure, Category = "Lumina|Switch",
		meta = (DisplayName = "Not Equal (Class)", CompactNodeTitle = "!=", Keywords = "!= not equal class"))
	static bool NotEqual_ClassClass(TSubclassOf<UObject> A, TSubclassOf<UObject> B);
};
