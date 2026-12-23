using UnrealBuildTool;
public class DustBreakEditorTarget : TargetRules {
 public DustBreakEditorTarget(TargetInfo Target) : base(Target) {
  Type=TargetType.Editor;
  DefaultBuildSettings=BuildSettingsVersion.V5;
  ExtraModuleNames.Add("DustBreak");
 }
}
