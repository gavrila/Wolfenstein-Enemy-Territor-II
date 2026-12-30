# Development plan

[ET: Legacy](https://github.com/etlegacy/etlegacy) and its [documentation](https://etlegacy.readthedocs.io/) guide feature planning. Compatibility with existing servers and mods is outside the current scope.

See the [roadmap](ROADMAP.md) for the feature checklist.

| Milestone | Acceptance test |
|---|---|
| 0.1.0 | Start the editor and arena. Verify server hit decisions and matching scores after elimination and reconnection. |
| 0.2.0 | Compare movement and collision on both clients while jumping, changing stance and climbing. |
| 0.3.0 | Check hit zones, reloads and ammunition after switching weapons. |
| 0.4.0 | Test each role, including repairs, revives and class equipment restrictions. |
| 0.5.0 | Complete the server matrix below. Test voting, spectators and team balance. Measure server load before evaluating 32v32. |
| 0.6.0 | Test collision, spawns, objectives and timeout victories on each of the six classic maps. Swap sides and compare times. |
| 0.7.0 | Verify that opponents cannot see private markers. Check HUD scaling and scoreboard accuracy. |
| 0.8.0 | Play both sides, test ties and progression resets, and replay a recorded match. |
| 0.9.0 | Compare readability and frame times on NVIDIA, AMD and Intel systems at 1080p and 1440p. |
| 1.0.0 | Install each package on a clean host, apply an update and join a match. |

Test DirectX 12 on Windows and Vulkan on Linux. Publish frame rates with hardware specifications, driver version, settings and player count.

## Dedicated servers

Alpha 0.1 prioritizes Linux and Windows hosts. Each server should run independently of the client without a dedicated GPU. Both should use the same configuration format for map, port, player limit and round duration.

### Acceptance tests for each host

1. Start the server from the command line on a machine without the client. Verify the map, port and protocol version in the log.
2. Connect one Linux client and one Windows client simultaneously. Join opposite teams and compare scores, eliminations and respawns.
3. Disconnect and reconnect each client in turn. Verify that the match continues and new players can use vacant slots.
4. Finish a round, shut down cleanly and restart with the same configuration. Verify that the server accepts new connections.

| Host | Linux client | Windows client | Mixed match |
|---|---|---|---|
| Linux | Untested | Untested | Untested |
| Windows | Untested | Untested | Untested |
