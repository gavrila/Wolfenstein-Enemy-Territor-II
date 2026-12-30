# Wolfenstein: Enemy Territor II

An independent, unofficial World War II multiplayer FPS prototype built with C++ and Unreal Engine 5.5. Teams fight over objectives that change the routes available to both sides.

**Alpha 0.1 is in development.** The source includes a simple test arena, team assignment, server-side hit detection and wave respawns. The standalone rules tests have passed. Unreal builds and network play still need verification. No executable is available yet.

[Build and test](BUILD.md) · [Roadmap](ROADMAP.md) · [Acceptance tests](PLAN.md) · [Map concepts](MAPS.md)

## Switch 17 concept art

These three AI-generated mockups illustrate the proposed look of the game. The current prototype uses a simple test arena.

### Main menu

![A radio operator at the mountain depot beside the main menu, with Deploy highlighted](docs/concepts/Menu.png)

### Limbo — deployment and loadout

![An engineer beside a tactical map showing spawn points, the viaduct and the tunnel, with equipment choices on the right](docs/concepts/Limbo.png)

### Gameplay — escort the railcar

![First-person view of a teammate advancing along the tracks toward the railcar and signal tower](docs/concepts/Gameplay.png)

## Map and interface concepts

These AI-generated mockups explore two missions, the multiplayer scoreboard and the post-match report.

### Fog Harbor — escort the gold

![A squad escorts a truck loaded with gold across the harbor bridge](docs/concepts/FogHarbor.png)

### Palm Springs Outpost — disable the relay

![Two soldiers wade across an oasis toward the radio towers above the village](docs/concepts/PalmSpringsOutpost.png)

### Fog Harbor — scoreboard

![A six versus six scoreboard with player classes, kills, deaths, XP and ping](docs/concepts/Scoreboard.png)

### After Action Report

![Victory at Palm Springs Outpost with mission time and XP earned for combat, teamwork and objectives](docs/concepts/AfterActionReport.png)

## Planned first match

In [Switch 17](MAPS.md#switch-17), attackers must escort a railcar carrying radio equipment out of a mountain depot. They can take the exposed viaduct or the longer tunnel. A signal reveals their choice to the defenders, who can reposition before the railcar reaches the junction. The first 6v6 playtest will measure how often teams choose each route and how they adapt.

## Alpha 0.1 platforms

Dedicated servers on both platforms come first. We plan to ship four separate packages.

| Platform | Game client | Dedicated server |
|---|---|---|
| Linux | Vulkan | Headless, managed from the terminal |
| Windows | DirectX 12 | Headless, managed from PowerShell |

Players on both systems should be able to join the same match on either host. See the [compatibility tests](PLAN.md#dedicated-servers).

## Project identity

This is a working title. Before releasing the game, we will choose an original name or obtain permission to use the current one. We write our own code and design original environments, characters, interfaces, sounds and materials.
