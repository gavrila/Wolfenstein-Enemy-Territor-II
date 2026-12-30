# Development plan

[ET: Legacy](https://github.com/etlegacy/etlegacy) and its [documentation](https://etlegacy.readthedocs.io/) guide feature planning. Compatibility with existing servers, mods and maps is outside the current scope.

| Milestone | Planned features | Acceptance test |
|---|---|---|
| 0.1 | Dedicated server, two teams, sprint, air control, one weapon and wave respawns | Verify that the server resolves hits and both clients agree on game state after elimination and reconnection. |
| 0.2 | Switch 17 blockout, engineer, medic, repairs and revives | Test both routes, contested movement and timeout victories. Swap sides and compare times. |
| 0.3 | Soldier, support, scout, ammunition, markers, tactical map and quick chat | Check that every role contributes to at least one phase and opponents cannot see private markers. |
| 0.4 | Stopwatch mode, campaigns, experience, voting, spectators and server browser | Play both sides, test ties and verify progression resets. |
| 0.5 | PBR materials, optional dynamic lighting, spatial audio, scalable HUD and competitive preset | Compare readability and frame times on NVIDIA, AMD and Intel systems at 1080p and 1440p. |
| Later | 16v16, bots, mapping tools, mods and replays | Measure server load before evaluating 32v32. |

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
