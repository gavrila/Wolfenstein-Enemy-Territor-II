# Development roadmap

**Current milestone — 0.1.0.** The next step is to verify the Windows toolchain and compile FrontEditor. Follow the [build guide](BUILD.md). Check off gameplay features after they pass the [acceptance tests](PLAN.md).

**First playable match** — Verify Unreal Engine, compile the project, test movement, connect two players to one server and build a playable [Switch 17](MAPS.md#switch-17) blockout. Dedicated server testing starts in 0.1.0 and continues throughout development.

## 0.1.0 — Project setup and first build

- [x] Create the GitHub repository
- [x] Publish English documentation
- [x] Publish seven concept images
- [x] Set up the C++ module and build targets
- [x] Confirm Git is installed on the Windows development PC
- [x] Run standalone C++ tests for teams, damage and respawn waves on Linux
- [ ] Verify Visual Studio 2022, MSVC v143 and Windows SDK
- [ ] Install and verify Unreal Engine 5.5.4
- [ ] Clone the project on Windows
- [ ] Compile FrontEditor and open the test arena
- [ ] Test two teams, firing, scoring and respawn waves with two clients
- [ ] Run the first [dedicated server tests](PLAN.md#dedicated-servers) on Linux and Windows

## 0.2.0 — Movement

- [ ] Walk and run
- [ ] Sprint and stamina
- [ ] Jump, air control and strafe jumping
- [ ] Crouch and prone
- [ ] Lean left and right
- [ ] Climb ladders
- [ ] Swim
- [ ] Apply fall damage
- [ ] Test collisions and stance changes
- [ ] Adjust mouse sensitivity and field of view

## 0.3.0 — Weapons and combat

- [ ] MP40 and Thompson
- [ ] Kar98k and M1 Garand
- [ ] Colt 1911 and Luger P08
- [ ] MG42
- [ ] Grenades and knife
- [ ] Flamethrower
- [ ] Mortar
- [ ] Panzerfaust
- [ ] Recoil, reloading and weapon switching
- [ ] Headshots and hit zones
- [ ] Original weapon sounds and animations

## 0.4.0 — Classes and progression

- [ ] Soldier — heavy weapons
- [ ] Medic — healing, medkits and revives
- [ ] Engineer — construction, repairs, mines and demolition
- [ ] Field Ops — ammunition, artillery and air support
- [ ] Covert Ops — reconnaissance, disguise and sabotage
- [ ] Experience, skills and ranks
- [ ] Ability charge bar and class equipment

## 0.5.0 — Multiplayer and dedicated servers

- [ ] Validate Windows and Linux dedicated servers with mixed clients
- [ ] Test 6v6, then 16v16 and 32v32 under load
- [ ] Master server, server browser and direct IP connections
- [ ] External server.cfg configuration
- [ ] RCON, administrator permissions and referee tools
- [ ] Kick, ban, mute and warn
- [ ] Call votes and balance teams automatically
- [ ] Spectator mode
- [ ] Persistent XP
- [ ] Anti-cheat checks
- [ ] Automatic map and mod downloads

## 0.6.0 — Switch 17

- [ ] Build terrain, buildings and warehouses
- [ ] Lay tracks and place the train and railcars
- [ ] Connect the viaduct and tunnel routes
- [ ] Add Allied, Axis and forward spawns
- [ ] Add a command post and destructible objectives
- [ ] Implement the track switch and railcar escort
- [ ] Add lighting and atmospheric effects
- [ ] Profile frame times and playtest team balance

### Proposed map rotation

| Order | Original map | Gameplay reference |
|---|---|---|
| 1 | Switch 17 | Supply Depot |
| 2 | Fog Harbor | Gold Rush |
| 3 | Palm Springs Outpost | Oasis |
| 4 | Carpathian Echo | Radar |
| 5 | Salt Point Lighthouse | Battery |
| 6 | Frozen Crossing | Fueldump |
| 7 | Black Coast | Beach |
| 8 | Iron Fortress | Assault |

## 0.7.0 — Interface

- [ ] Main menu and loading screen
- [ ] Limbo menu with team, class and weapon selection
- [ ] Scoreboard on Tab
- [ ] Scalable HUD, minimap, team markers and kill feed
- [ ] Tactical map
- [ ] Global chat, team chat, voice chat and quick messages
- [ ] After Action Report
- [ ] Settings and command console

## 0.8.0 — Game modes

- [ ] Objective
- [ ] Stopwatch
- [ ] Campaign
- [ ] Last Man Standing
- [ ] Team Deathmatch
- [ ] Capture the Flag
- [ ] Competitive 6v6
- [ ] AI bots
- [ ] Match readiness and warmup
- [ ] Demo recording and replay

## 0.9.0 — Graphics and optimization

- [ ] Competitive preset for older hardware
- [ ] Low, Medium, High and Ultra presets
- [ ] Test DirectX 11 and 12 on Windows and Vulkan on Linux
- [ ] Evaluate DLSS, FSR and XeSS
- [ ] HD and 4K textures, PBR materials and optional dynamic lighting
- [ ] Advanced animations and spatial audio
- [ ] Optimize network traffic
- [ ] Publish performance benchmarks

## 1.0.0 — Release

- [ ] Windows installer and Linux client
- [ ] Windows and Linux dedicated server packages
- [ ] Automatic updates
- [ ] Map editor and mod SDK
- [ ] Administrator documentation
- [ ] Review licenses and clear the release title
- [ ] Publish the release
