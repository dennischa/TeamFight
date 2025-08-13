using UnrealBuildTool;
using System.Collections.Generic;

public class TeamFightClientTarget : TargetRules
{
	public TeamFightClientTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Client;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

		ExtraModuleNames.AddRange(new string[] { "TeamFight" });
	}
}