using UnrealBuildTool;
using System.Collections.Generic;

public class OperationEuropeanFrontEditorTarget : TargetRules
{
	public OperationEuropeanFrontEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.Add("OperationEuropeanFront");
	}
}
