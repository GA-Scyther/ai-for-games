// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AIAgent : ModuleRules
{
	public AIAgent(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate", 
			"AIModule"
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"AIAgent",
			"AIAgent/Variant_Platforming",
			"AIAgent/Variant_Platforming/Animation",
			"AIAgent/Variant_Combat",
			"AIAgent/Variant_Combat/AI",
			"AIAgent/Variant_Combat/Animation",
			"AIAgent/Variant_Combat/Gameplay",
			"AIAgent/Variant_Combat/Interfaces",
			"AIAgent/Variant_Combat/UI",
			"AIAgent/Variant_SideScrolling",
			"AIAgent/Variant_SideScrolling/AI",
			"AIAgent/Variant_SideScrolling/Gameplay",
			"AIAgent/Variant_SideScrolling/Interfaces",
			"AIAgent/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
