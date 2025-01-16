using UnrealBuildTool;

public class IUGameplay : ModuleRules
{
    public IUGameplay(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core", // core
        });
        PrivateDependencyModuleNames.AddRange(new[]
        {
            "CoreUObject", "Engine", // core
            "EnhancedInput", // input
        });
    }
}