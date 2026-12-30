using UnrealBuildTool;

public class FrontClientTarget : TargetRules
{
    public FrontClientTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Client;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("Front");
    }
}
