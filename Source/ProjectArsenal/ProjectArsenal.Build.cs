// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ProjectArsenal : ModuleRules
{
	public ProjectArsenal(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayTags",
			"UMG",
			"CommonUI",
			"ModelViewViewModel"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Slate",
			"SlateCore",
			"CommonInput"
		});
	}
}
