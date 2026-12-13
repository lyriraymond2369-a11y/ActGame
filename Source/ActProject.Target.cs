using UnrealBuildTool;
using System.Collections.Generic;

public class ActProjectTarget : TargetRules
{
	public ActProjectTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ActProject");
	}
}
