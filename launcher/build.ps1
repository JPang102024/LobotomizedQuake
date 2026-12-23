# Builds LobotomizedQuake.exe into the player folder (Release\LobotomizedQuake next to this project),
# using the C# compiler that comes with Windows:
#   powershell -ExecutionPolicy Bypass -File LobotomizedQuake\launcher\build.ps1
$ErrorActionPreference = 'Stop'
$csc = "$env:WINDIR\Microsoft.NET\Framework64\v4.0.30319\csc.exe"
if (-not (Test-Path $csc)) { throw "The C# compiler was not found: $csc" }
$out = Join-Path (Split-Path (Split-Path $PSScriptRoot)) 'Release\LobotomizedQuake'
New-Item -ItemType Directory -Force "$out\data" | Out-Null
& $csc /nologo /target:winexe /optimize+ /platform:anycpu /r:System.Windows.Forms.dll "/out:$out\LobotomizedQuake.exe" "$PSScriptRoot\Launcher.cs"
if ($LASTEXITCODE -ne 0) { throw 'The launcher did not compile.' }
Copy-Item "$PSScriptRoot\README.txt" "$out\README.txt"
"Built $out\LobotomizedQuake.exe"
