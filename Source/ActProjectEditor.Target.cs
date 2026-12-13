using UnrealBuildTool;
using System.Collections.Generic;

public class ActProjectEditorTarget : TargetRules
{
	public ActProjectEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("ActProject");
	}
}
