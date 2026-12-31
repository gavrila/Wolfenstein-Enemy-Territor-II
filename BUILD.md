# Build and test Alpha 0.1

Front targets Unreal Engine 5.9. Obtain the engine separately. Players will only need a packaged client once one is available. The project currently ships as source only.

## Test the rules without Unreal Engine

From the repository root on Linux, run `g++ -std=c++17 Tests/Rules.cpp -o /tmp/front-test && /tmp/front-test`. Exit code 0 means the team assignment, damage and respawn wave tests passed. This test does not exercise Unreal networking.

## Prepare the engine

Use the same UE 5.9 revision on both platforms. Follow Epic’s guides to [download the engine source](https://dev.epicgames.com/documentation/en-us/unreal-engine/downloading-source-code-in-unreal-engine) and [build dedicated servers](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-dedicated-servers-in-unreal-engine). Allow several hundred GB of SSD space for source, builds and caches, depending on configuration.

- **Windows x64** — Install Visual Studio 2022 with Game development with C++, MSVC and the Windows SDK. Run Setup.bat and GenerateProjectFiles.bat from the engine directory. Build UE5 using Development Editor / Win64.
- **Linux x86_64** — Run `./Setup.sh`, `./GenerateProjectFiles.sh` and `make UnrealEditor` from the engine directory.

## Test in the editor

Set UE_ROOT to the directory containing Engine. Run the following commands from the directory containing Front.uproject.

### Windows PowerShell

```powershell
$project = (Resolve-Path .\Front.uproject).Path
& "$env:UE_ROOT\Engine\Build\BatchFiles\Build.bat" FrontEditor Win64 Development "-Project=$project" -WaitMutex
& "$env:UE_ROOT\Engine\Binaries\Win64\UnrealEditor.exe" $project /Engine/Maps/Entry
```

### Linux

```bash
"$UE_ROOT/Engine/Build/BatchFiles/Linux/Build.sh" FrontEditor Linux Development -Project="$PWD/Front.uproject"
"$UE_ROOT/Engine/Binaries/Linux/UnrealEditor" "$PWD/Front.uproject" /Engine/Maps/Entry
```

In the Play menu, select Play As Client, two players and New Editor Window. Check that the HUD shows different teams. Move with WASD, aim with the mouse, jump with Space and fire with the left mouse button. Cylinders represent players in a simple test arena. Four valid hits should eliminate an opponent. Check the score and verify that the player respawns at the next eight-second boundary on the server clock.

## Package development builds

### Windows PowerShell

```powershell
$uat = "$env:UE_ROOT\Engine\Build\BatchFiles\RunUAT.bat"
& $uat BuildCookRun "-project=$PWD\Front.uproject" -server -noclient -serverplatform=Win64 -serverconfig=Development -build -cook -stage -pak -archive "-archivedirectory=$PWD\Saved\Server"
& $uat BuildCookRun "-project=$PWD\Front.uproject" -client -platform=Win64 -clientconfig=Development -build -cook -stage -pak -archive "-archivedirectory=$PWD\Saved\Client"
```

### Linux

```bash
uat="$UE_ROOT/Engine/Build/BatchFiles/RunUAT.sh"
"$uat" BuildCookRun -project="$PWD/Front.uproject" -server -noclient -serverplatform=Linux -serverconfig=Development -build -cook -stage -pak -archive -archivedirectory="$PWD/Saved/Server"
"$uat" BuildCookRun -project="$PWD/Front.uproject" -client -platform=Linux -clientconfig=Development -build -cook -stage -pak -archive -archivedirectory="$PWD/Saved/Client"
```

## Connect to a server

Launch FrontServer.exe or ./FrontServer.sh with `/Engine/Maps/Entry -port=7777 -log`. On the same machine, launch FrontClient.exe or ./FrontClient.sh with `127.0.0.1:7777 -log`. For LAN testing, replace 127.0.0.1 with the host address and allow UDP port 7777 on the test network. Repeat the [compatibility tests](PLAN.md#dedicated-servers) for each host. Dedicated server builds and networking remain unverified.

## Windows development profile

FrontEditor compiled on Windows x64 with UE 5.9.0, MSVC 14.44.35230 and Windows SDK 10.0.26100.0. Close the Unreal project browser before building if Live Coding is active. All four targets use the selected engine's default build settings. The runtime module declares Core, CoreUObject, Engine and InputCore. No external C++ library is declared.

From PowerShell in the repository root, run:

```powershell
.\TestRules.cmd
.\BuildLocal.ps1 -Launch
```

The test uses VS 2022 Community with MSVC 14.44 and treats warnings as errors. It covers game rules only. The build script checks Engine/Build/Build.version under UE_ROOT, then the user profile or Program Files when UE_ROOT is unset. Pass -EngineRoot with a custom path if needed. Omit -Launch for a build only. Check the engine's bundled .NET SDK and UnrealBuildTool if startup fails.

For the i7-2700K and 14 GB RAM, the build requests two parallel actions. For the GTX 970, the optional editor launch requests a 1600 × 900 window, 85% screen percentage, a 1500 MB texture streaming pool and a 60 FPS cap. Editor viewport overrides may change the effective resolution. Verify with stat unit and stat streaming before increasing quality. These settings are session-local and have not been benchmarked.

Keep private inputs in Saved/Private and private experimental content in /Game/PrivateLocal. The latter is excluded from cooking. Never reference it from shared assets. Git ignore rules do not prevent forced staging or manual copying. Review staged paths before sharing.

## Windows loopback test

Run ` .\BuildLocal.ps1 ` and then ` .\TestNetwork.ps1 ` from the project root. The test launches a UE 5.9 editor-hosted dedicated server on 127.0.0.1:17777 and two headless game clients. Pass -EngineRoot to override the default user installation. The script ends its own test processes and saves their logs under Saved/Network-<PID>.

With -FrontNetTest, the team 1 client fires four times using the regular server RPC. Both clients must observe opposite spawn positions, floor collision, a 1–0 score and full health after respawn. The test does not exercise physical keyboard input, reconnection, packaged builds or remote networking.
