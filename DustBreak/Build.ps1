param([string]$Engine = "C:\Program Files\Epic Games\UE_5.6", [switch]$Android, [switch]$Open)
$ErrorActionPreference="Stop"
Set-Location $PSScriptRoot
$project=Join-Path $PSScriptRoot "DustBreak.uproject"
$batch=Join-Path $Engine "Engine\Build\BatchFiles"
if (!(Test-Path "$batch\Build.bat")) {throw "Pass the installed UE 5.6 directory using -Engine."}
function Invoke-CheckedProcess($Program, [string[]]$Arguments) {
 & $Program @Arguments
 if($LASTEXITCODE -ne 0){throw "$Program failed with $LASTEXITCODE"}
}
$pin="622006c68134c3aab1d022fa1a00483350d9f52c"
$plugin="Plugins/glTFRuntime"
if (!(Test-Path $plugin)){
 Invoke-CheckedProcess "git" @("clone","--no-checkout","https://github.com/rdeioris/glTFRuntime.git",$plugin)
 Invoke-CheckedProcess "git" @("-C",$plugin,"checkout","--detach",$pin)
}
if ((git -C $plugin rev-parse HEAD) -ne $pin) {throw "Existing plugin differs from the expected revision. Check the checkout before proceeding."}
Invoke-CheckedProcess "$batch\Build.bat" @("DustBreakEditor","Win64","Development","-Project=$project","-WaitMutex")
if ($Android) {
 Invoke-CheckedProcess "$batch\RunUAT.bat" @("BuildCookRun","-project=$project","-platform=Android","-cookflavor=ASTC","-clientconfig=Development","-build","-cook","-stage","-package","-pak","-archive","-archivedirectory=$PSScriptRoot/Builds","-unattended","-utf8output")
}
if ($Open){ & "$Engine\Engine\Binaries\Win64\UnrealEditor.exe" $project }
