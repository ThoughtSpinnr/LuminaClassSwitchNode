// Copyright 2026 Lumina Interactive. All Rights Reserved.

using UnrealBuildTool;

public class LuminaBlueprintUtilsEditor : ModuleRules
{
	public LuminaBlueprintUtilsEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"LuminaBlueprintUtils" // this plugin's runtime module: gives us ULuminaClassSwitchLibrary
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Slate",
			"SlateCore",
			"BlueprintGraph",  // UK2Node_Switch, UK2Node_CallFunction, UK2Node_IfThenElse
			"KismetCompiler",  // FKismetCompilerContext
			"UnrealEd",
			"GraphEditor",
			"Kismet"           // FBlueprintEditorUtils
		});
	}
}
