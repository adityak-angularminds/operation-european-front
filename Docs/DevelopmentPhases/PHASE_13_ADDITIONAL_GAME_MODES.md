# PHASE 13 — Additional Game Modes

## 1. Phase Overview
Validate and polish **Free For All** (`AOEFFreeForAllGameMode`), **Capture The Flag** (`AOEFCaptureTheFlagGameMode` + `AOEFFlagActor`), and **Objective Control** (`AOEFObjectiveControlGameMode` + `AOEFObjectiveZone`).

## 2. Objectives
- Verify individual FFA scoring/spawns, CTF flag carry/drop/return/capture, and Objective Control zone capture/ticking.

## 3. Scope
`AOEFFreeForAllGameMode`, `AOEFCaptureTheFlagGameMode`, `AOEFFlagActor`, `AOEFObjectiveControlGameMode`, `AOEFObjectiveZone`.

## 4. Out of Scope
New custom modes beyond the 4 core modes.

## 5. Prerequisites
Phase 12 Team Deathmatch.

## 6. Required Agents
- `04_MULTIPLAYER_AGENT`, `07_MAP_ENVIRONMENT_AGENT`, `10_QA_TESTING_AGENT`

## 7. Technical Architecture
All 3 modes inherit `AOEFMatchGameModeBase` for shared match timer, respawn queue, and enemy-aware spawn selection.

## 8. Detailed Implementation Steps
1. Verify `AOEFFreeForAllGameMode` sets `EOEFTeam::None` and uses neutral spawns (`ShouldUseTeamSpawns() == false`).
2. Verify `AOEFFlagActor` drops on carrier death, returns on teammate touch, and scores on enemy base touch.
3. Verify `AOEFObjectiveZone` 0.5s server evaluation replicates `CaptureProgress` and `OwningTeam` to HUD.

## 9. Required Files and Classes
- Implemented: `OEFFreeForAllGameMode.*`, `OEFCaptureTheFlagGameMode.*`, `OEFFlagActor.*`, `OEFObjectiveControlGameMode.*`, `OEFObjectiveZone.*`

## 10. Unreal Engine Configuration
`?game=` URL routing in `AOEFLobbyGameMode::ResolveGameModeClassPath`.

## 11. Dependencies
`L_EuropeanVillage` with placed `AOEFFlagActor`s and `AOEFObjectiveZone`s.

## 12. Integration Requirements
HUD must display flag status (CTF) and zone ownership bars (OBJ).

## 13. Testing Strategy
Execute `TEST 10` (All game modes) across 2–16 players.

## 14. Acceptance Criteria
- All 4 modes launch from Lobby, replicate state accurately, and conclude cleanly.

## 15. Potential Risks
Flag falling out of world bounds if carrier dies on map edge.

## 16. Common Failure Scenarios
Forgetting to place `AOEFFlagActor` or `AOEFObjectiveZone` in a map.

## 17. Rollback Strategy
Revert mode-specific files without impacting TDM.

## 18. Documentation Updates
`Docs/GAME_DESIGN_DOCUMENT.md`, `Docs/TESTING_PLAN.md`.

## 19. Deliverables
All 4 GameModes verified (`REVIEW_REQUIRED`).

## 20. Definition of Done
FFA, CTF, and Objective Control tested and passed in multiplayer.
