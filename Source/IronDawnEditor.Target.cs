using UnrealBuildTool;
public class IronDawnEditorTarget : TargetRules { public IronDawnEditorTarget(TargetInfo Target) : base(Target) { Type=TargetType.Editor; DefaultBuildSettings=BuildSettingsVersion.V5; ExtraModuleNames.Add("IronDawn"); } }
