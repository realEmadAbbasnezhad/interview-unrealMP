// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class InterviewUnrealMP : ModuleRules
{
	public InterviewUnrealMP(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "InputCore", "HeadMountedDisplay",
			"EnhancedInput", "PhysicsCore", "AIModule", "GameplayTasks"
		});
	}
}