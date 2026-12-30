using UnrealBuildTool;

public class FrontEditorTarget : TargetRules
{
    public FrontEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("Front");
    }
}
