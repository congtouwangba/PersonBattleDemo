using UnrealBuildTool;
using System.Collections.Generic;

public class PersonBattleDemoTarget : TargetRules
{
	public PersonBattleDemoTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("PersonBattleDemo");
	}
}
