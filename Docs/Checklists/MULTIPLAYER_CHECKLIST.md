# Multiplayer Replication & Gameplay Checklist

- [x] Server-authoritative hitscan (`ServerFire`), damage (`OnTakeAnyDamage`), and reload (`ServerReload`)
- [x] Friendly-fire prevention in team modes (`AreSameTeam`)
- [x] `AOEFMatchGameModeBase` shared match timer, respawn queue, and enemy-aware spawn selection
- [x] All 4 GameModes implemented (`TDM`, `FFA`, `CTF` + `AOEFFlagActor`, `OBJ` + `AOEFObjectiveZone`)
- [x] `AOEFGameStateBase` replicates `MatchPhase`, `AlliedScore`, `AxisScore`, `RemainingMatchTime`, `WinningTeam`
- [x] `AOEFPlayerState` replicates `Team`, `bIsReady`, `bIsHost`, `Kills`, `Deaths`, `PlayerScore`
- [ ] Multi-client PIE verification for TDM, FFA, CTF, and Objective Control
- [ ] 16-player stress test verified without state desync
