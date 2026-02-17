// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GasGuide : ModuleRules
{
	public GasGuide(ReadOnlyTargetRules Target) : base(Target)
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
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"GasGuide",
			"GasGuide/GAS",
			"GasGuide/Variant_Platforming",
			"GasGuide/Variant_Platforming/Animation",
			"GasGuide/Variant_Combat",
			"GasGuide/Variant_Combat/AI",
			"GasGuide/Variant_Combat/Animation",
			"GasGuide/Variant_Combat/Gameplay",
			"GasGuide/Variant_Combat/Interfaces",
			"GasGuide/Variant_Combat/UI",
			"GasGuide/Variant_SideScrolling",
			"GasGuide/Variant_SideScrolling/AI",
			"GasGuide/Variant_SideScrolling/Gameplay",
			"GasGuide/Variant_SideScrolling/Interfaces",
			"GasGuide/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
