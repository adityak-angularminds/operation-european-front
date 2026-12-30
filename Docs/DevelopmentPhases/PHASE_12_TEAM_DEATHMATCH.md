# PHASE 12 — Team Deathmatch

## 1. Phase Overview
Validate and polish **Team Deathmatch** (`AOEFTeamDeathmatchGameMode`) as the primary vertical-slice game mode.

## 2. Objectives
- Verify team balancing, kill/death/score tracking, 50-kill limit, match timer, respawning, and winner announcement.

## 3. Scope
`AOEFTeamDeathmatchGameMode`, `AOEFGameStateBase`, `AOEFPlayerState`, HUD & Scoreboard integration.

## 4. Out of Scope
FFA, CTF, Objective Control (Phase 13).

## 5. Prerequisites
Phases 05, 10, 11.

## 6. Required Agents
- `04_MULTIPLAYER_AGENT`, `03_GAMEPLAY_AGENT`, `10_QA_TESTING_AGENT`

## 7. Technical Architecture
`AOEFTeamDeathmatchGameMode` inherits `AOEFMatchGameModeBase`, awards `+1` team score and `+100` player score per kill, and calls `EndMatch` when `KillLimit` or `RemainingMatchTime <= 0` is reached.

## 8. Detailed Implementation Steps
1. Compile `AOEFTeamDeathmatchGameMode` and bind `OnMatchEnded` to Post-Match UI.
2. Verify `GetSortedScoreboard()` sorting on `WBP_Scoreboard`.
3. Test 4-second respawn timer and team-tagged `PlayerStart` selection.

## 9. Required Files and Classes
- Implemented: `AOEFTeamDeathmatchGameMode`, `AOEFMatchGameModeBase`, `AOEFGameStateBase`, `AOEFPlayerState`

## 10. Unreal Engine Configuration
Default `KillLimit = 50`, `DefaultMatchDurationSeconds = 600.0f`.

## 11. Dependencies
`L_EuropeanVillage`, `WBP_HUD`, `WBP_Scoreboard`.

## 12. Integration Requirements
Launched via `AOEFLobbyGameMode` with `?game=/Script/OperationEuropeanFront.OEFTeamDeathmatchGameMode`.

## 13. Testing Strategy
Execute TDM multi-client PIE & LAN tests (kill limit victory, timer expiry victory, draw, mid-match disconnect).

## 14. Acceptance Criteria
- Zero score desyncs; server-authoritative match completion triggers cleanly on all clients.

## 15. Potential Risks
Respawn timer firing after `PostMatch` starts (mitigated by `EndMatch` clearing `RespawnTimers`).

## 16. Common Failure Scenarios
Self-kills or disconnects awarding enemy team points.

## 17. Rollback Strategy
Revert `OEFTeamDeathmatchGameMode.*`.

## 18. Documentation Updates
`Docs/GAME_DESIGN_DOCUMENT.md`, `Docs/TESTING_PLAN.md`.

## 19. Deliverables
Verified TDM vertical slice (`REVIEW_REQUIRED`).

## 20. Definition of Done
TDM vertical slice tested and passed across multiple clients.
