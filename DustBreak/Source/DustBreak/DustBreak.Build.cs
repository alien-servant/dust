using UnrealBuildTool;
public class DustBreak : ModuleRules {
 public DustBreak(ReadOnlyTargetRules Target) : base(Target) {
  PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs;
  PublicDependencyModuleNames.AddRange(new[]{"Core","CoreUObject","Engine","InputCore","glTFRuntime"});
 }
}
