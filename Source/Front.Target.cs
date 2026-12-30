using UnrealBuildTool;

public class FrontTarget : TargetRules
{
    public FrontTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("Front");
    }
}
