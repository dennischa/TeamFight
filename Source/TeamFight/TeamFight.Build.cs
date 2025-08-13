// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TeamFight : ModuleRules
{
	public TeamFight(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicIncludePaths.AddRange(new string[] {"TeamFight"});

        PublicDependencyModuleNames.AddRange(new string[]
        {
	        "Core", "CoreUObject", "Engine", "InputCore", "HeadMountedDisplay", "NavigationSystem", "AIModule", "Niagara", "EnhancedInput",
	        "GameplayTasks"
        });
    }
}
