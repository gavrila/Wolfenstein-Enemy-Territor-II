param([string]$EngineRoot = "$HOME\Epic Games\UE_5.9")
$ErrorActionPreference = 'Stop'
$ue = "$EngineRoot\Engine\Binaries\Win64\UnrealEditor.exe"
$dir = "$PSScriptRoot\Saved\Network-$PID"
New-Item -ItemType Directory -Path $dir | Out-Null
Write-Output $dir
$jobs = @()
function Start-FrontInstance($role,$options) {
    $arguments = '"{0}\Front.uproject" {1} -nullrhi -nosound -unattended -NoLiveCoding -NoSplash -FrontNetTest -forcelogflush -NoSteam -DisablePlugins=ModelContextProtocol -ModelContextProtocolPort={4} -ExecCmds="t.MaxFPS 30" -abslog="{2}\{3}.log"' -f $PSScriptRoot,$options,$dir,$role,(18100+$jobs.Count)
    Start-Process $ue -ArgumentList $arguments -WindowStyle Hidden -PassThru
}
try {
    $jobs += Start-FrontInstance Server '/Engine/Maps/Entry -server -port=17777 -multihome=127.0.0.1'
    for ($i=0; $i -lt 120; $i++) {
        Start-Sleep 2
        if ($jobs[0].HasExited) { throw 'Server exited' }
        if (!(Test-Path "$dir\Server.log")) { continue }
        if (Select-String "$dir\Server.log" -Pattern 'listening on port 17777|listening on .*17777' -Quiet -ErrorAction SilentlyContinue) { break }
    }
    if ($i -ge 120) { throw 'Server did not listen' }
    foreach ($role in 'A','B') {
        $jobs += Start-FrontInstance $role "127.0.0.1:17777 -game"
        Start-Sleep 3
    }
    for ($i=0; $i -lt 120; $i++) {
        Start-Sleep 2
        if ($jobs.HasExited -contains $true) { throw 'An instance exited early' }
        if (!(Test-Path "$dir\A.log") -or !(Test-Path "$dir\B.log")) { continue }
        $a = Get-Content "$dir\A.log" -Raw -ErrorAction SilentlyContinue
        $b = Get-Content "$dir\B.log" -Raw -ErrorAction SilentlyContinue
        $one = 'team=1 hp=100 score=1 peer=2 hp=100 score=0 floor=1 pos=X=-1650\.'
        $two = 'team=2 hp=100 score=0 peer=1 hp=100 score=1 floor=1 pos=X=1650\.'
        if (($a -match $one -and $b -match $two) -or ($b -match $one -and $a -match $two)) {
            if (Select-String "$dir\*.log" -Pattern ': Error:|Fatal error|Ensure condition failed' -Quiet) { throw 'Runtime errors in logs' }
            Write-Output 'Both clients confirmed the score, respawn and floor collision.'
            return
        }
    }
    throw 'Replication test timed out'
} finally {
    foreach ($instance in $jobs) { if (!$instance.HasExited) { $instance.Kill() } }
}
