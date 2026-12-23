using UnrealBuildTool;
public class DustBreakTarget : TargetRules {
 public DustBreakTarget(TargetInfo Target) : base(Target) {
  Type=TargetType.Game;
  DefaultBuildSettings=BuildSettingsVersion.V5;
  ExtraModuleNames.Add("DustBreak");
 }
}
