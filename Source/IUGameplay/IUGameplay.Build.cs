using UnrealBuildTool;

public class IUGameplay : ModuleRules
{
    public IUGameplay(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core", "CoreUObject", "Engine", // core
            "EnhancedInput", // input
        });
    }
}