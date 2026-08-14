// Copyright 2026 Lumina Interactive. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "K2Node_Switch.h"
#include "K2Node_LuminaSwitchActorClass.generated.h"

class AActor;
class FKismetCompilerContext;
class UEdGraph;
class UEdGraphPin;
class FBlueprintActionDatabaseRegistrar;

/**
 * "Switch on Actor Class" (multi-cast).
 *
 * Inputs : one execution pin + one Actor object reference ("Selection").
 * Outputs: per class in PinClasses, an execution pin plus an "As X" object pin
 *          typed to that class, plus an optional Default pin.
 *
 * At compile time the node expands into a chain of Dynamic Cast nodes. The input
 * Actor is cast against each configured class in order; the first successful cast
 * fires that case's execution pin and drives the matching "As X" pin with the cast
 * result. If nothing matches, execution flows to Default.
 */
UCLASS(MinimalAPI, meta = (Keywords = "switch cast multicast multi actor class type lumina"))
class UK2Node_LuminaSwitchActorClass : public UK2Node_Switch
{
	GENERATED_BODY()

public:
	UK2Node_LuminaSwitchActorClass(const FObjectInitializer& ObjectInitializer);

	/** One output execution pin (+ "As X" pin) is created per entry. Edit these in the node's Details panel. */
	UPROPERTY(EditAnywhere, Category = "PinOptions")
	TArray<TSubclassOf<AActor>> PinClasses;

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
	virtual void RemovePinFromSwitchNode(UEdGraphPin* TargetPin) override;

protected:
	virtual void CreateSelectionPin() override;
	virtual void CreateCasePins() override;
	virtual FName GetPinNameGivenIndex(int32 Index) const override;

private:
	/** Name of the "As X" object output pin paired with the case at Index. */
	FName GetAsPinNameGivenIndex(int32 Index) const;
};
