using UnrealBuildTool;

public class FrontServerTarget : TargetRules
{
    public FrontServerTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Server;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("Front");
    }
}
