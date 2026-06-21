using UnrealBuildTool;

public class PersonBattleDemo : ModuleRules
{
	public PersonBattleDemo(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"UMG",
			"AIModule",
			"NavigationSystem",
			"GameplayTasks"
		});
	}
}
