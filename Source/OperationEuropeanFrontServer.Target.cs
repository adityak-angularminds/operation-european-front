using UnrealBuildTool;
using System.Collections.Generic;

public class OperationEuropeanFrontServerTarget : TargetRules
{
	public OperationEuropeanFrontServerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Server;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.Add("OperationEuropeanFront");
	}
}
