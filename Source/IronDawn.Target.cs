using UnrealBuildTool;
public class IronDawnTarget : TargetRules { public IronDawnTarget(TargetInfo Target) : base(Target) { Type=TargetType.Game; DefaultBuildSettings=BuildSettingsVersion.V5; ExtraModuleNames.Add("IronDawn"); } }
