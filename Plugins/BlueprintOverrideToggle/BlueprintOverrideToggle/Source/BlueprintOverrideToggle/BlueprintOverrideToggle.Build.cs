using UnrealBuildTool;

public class BlueprintOverrideToggle : ModuleRules
{
	public BlueprintOverrideToggle(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Slate",
			"SlateCore",
			"UnrealEd",
			"BlueprintGraph",
			"PropertyEditor"
		});
	}
}
