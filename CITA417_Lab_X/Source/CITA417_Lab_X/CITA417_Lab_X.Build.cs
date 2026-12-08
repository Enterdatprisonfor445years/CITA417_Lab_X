// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class CITA417_Lab_X : ModuleRules
{
	public CITA417_Lab_X(ReadOnlyTargetRules Target) : base(Target)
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
			"AIModule",
			"GameplayTasks",
			"NavigationSystem"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"CITA417_Lab_X",
			"CITA417_Lab_X/Variant_Platforming",
			"CITA417_Lab_X/Variant_Platforming/Animation",
			"CITA417_Lab_X/Variant_Combat",
			"CITA417_Lab_X/Variant_Combat/AI",
			"CITA417_Lab_X/Variant_Combat/Animation",
			"CITA417_Lab_X/Variant_Combat/Gameplay",
			"CITA417_Lab_X/Variant_Combat/Interfaces",
			"CITA417_Lab_X/Variant_Combat/UI",
			"CITA417_Lab_X/Variant_SideScrolling",
			"CITA417_Lab_X/Variant_SideScrolling/AI",
			"CITA417_Lab_X/Variant_SideScrolling/Gameplay",
			"CITA417_Lab_X/Variant_SideScrolling/Interfaces",
			"CITA417_Lab_X/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
