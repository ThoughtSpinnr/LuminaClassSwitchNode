// Copyright 2026 Lumina Interactive. All Rights Reserved.

using UnrealBuildTool;

public class LuminaBlueprintUtils : ModuleRules
{
	public LuminaBlueprintUtils(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine"
		});
	}
}
