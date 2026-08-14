// Copyright 2026 Lumina Interactive. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "K2Node_Switch.h"
#include "K2Node_LuminaSwitchClass.generated.h"

class FKismetCompilerContext;
class UEdGraph;
class UEdGraphPin;
class FBlueprintActionDatabaseRegistrar;

/**
 * "Switch on Blueprint Class".
 *
 * Inputs : one execution pin + one class reference ("Selection").
 * Outputs: one execution pin per class in PinClasses, plus an optional Default pin.
 *
 * At compile time the node expands into a chain of NotEqual(class) comparisons
 * feeding Branch nodes, routing execution to the first matching case.
 */
UCLASS(MinimalAPI, meta = (Keywords = "switch class blueprint type lumina"))
class UK2Node_LuminaSwitchClass : public UK2Node_Switch
{
	GENERATED_BODY()

public:
	UK2Node_LuminaSwitchClass(const FObjectInitializer& ObjectInitializer);

	/** One output execution pin is created per entry. Edit these in the node's Details panel. */
	UPROPERTY(EditAnywhere, Category = "PinOptions")
	TArray<TSubclassOf<UObject>> PinClasses;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

	//~ UEdGraphNode interface
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual FText GetTooltipText() const override;
	/** Without this the Details panel stays blank and PinClasses can't be edited. */
	virtual bool ShouldShowNodeProperties() const override { return true; }

	//~ UK2Node interface
	virtual void GetMenuActions(FBlueprintActionDatabaseRegistrar& ActionRegistrar) const override;
	virtual FText GetMenuCategory() const override;
	virtual void ExpandNode(FKismetCompilerContext& CompilerContext, UEdGraph* SourceGraph) override;

	//~ UK2Node_Switch interface
	virtual FEdGraphPinType GetPinType() const override;
	virtual void AddPinToSwitchNode() override;

protected:
	virtual void CreateSelectionPin() override;
	virtual void CreateCasePins() override;
	virtual void RemovePin(UEdGraphPin* TargetPin) override;
	virtual FName GetPinNameGivenIndex(int32 Index) const override;
};
