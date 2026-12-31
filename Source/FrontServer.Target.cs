using UnrealBuildTool;

public class FrontServerTarget : TargetRules
{
    public FrontServerTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Server;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Front");
    }
}
