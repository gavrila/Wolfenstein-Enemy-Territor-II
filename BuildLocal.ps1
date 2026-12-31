param([string]$EngineRoot = $env:UE_ROOT, [switch]$Launch)
$ErrorActionPreference = 'Stop'
if (!$EngineRoot -and (Test-Path "$HOME\Epic Games\UE_5.9\Engine\Build\Build.version")) { $EngineRoot = "$HOME\Epic Games\UE_5.9" }
if (!$EngineRoot) { $EngineRoot = "$env:ProgramFiles\Epic Games\UE_5.9" }
$engine = Join-Path $EngineRoot Engine
$version = Join-Path $engine Build\Build.version
if (!(Test-Path $version)) { throw "Engine missing at $engine. Set UE_ROOT to the UE 5.9 installation." }
$v = Get-Content $version -Raw | ConvertFrom-Json
if ($v.MajorVersion -ne 5 -or $v.MinorVersion -ne 9) { throw 'Expected Unreal Engine 5.9.' }
$project = Join-Path $PSScriptRoot Front.uproject
& "$engine\Build\BatchFiles\Build.bat" FrontEditor Win64 Development "-Project=$project" -WaitMutex -MaxParallelActions=2
if ($LASTEXITCODE) { throw "FrontEditor failed ($LASTEXITCODE)." }
if ($Launch) {
    & "$engine\Binaries\Win64\UnrealEditor.exe" $project /Engine/Maps/Entry -windowed -ResX=1600 -ResY=900 '-ExecCmds=sg.ShadowQuality 1,sg.EffectsQuality 0,sg.PostProcessQuality 0,sg.TextureQuality 1,sg.FoliageQuality 0,r.Streaming.PoolSize 1500,r.MotionBlurQuality 0,r.ScreenPercentage 85,t.MaxFPS 60'
}
