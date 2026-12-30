# PHASE 11 — First Multiplayer Map (European Village)

## 1. Phase Overview
Build **European Village** (`/Game/Maps/EuropeanVillage/L_EuropeanVillage`) as the first complete playable 2–16 player multiplayer map.

## 2. Objectives
- Greybox and detail a 140m × 110m 3-lane WWII European village using original or properly licensed assets.
- Place 16+ `PlayerStart`s (`8+ Allied`, `8+ Axis`), CTF flags, and Objective Control zones.

## 3. Scope
`[PLANNED]` `L_EuropeanVillage.umap`, lighting, collision, spawns, and objective actors.

## 4. Out of Scope
Remaining 3 maps (Phase 14).

## 5. Prerequisites
Phases 05, 08, 10.

## 6. Required Agents
- `07_MAP_ENVIRONMENT_AGENT`, `09_AUDIO_VFX_AGENT`, `10_QA_TESTING_AGENT`

## 7. Technical Architecture
3-lane tactical layout (West Courtyard, Central Fountain Square, East Orchard/Alley) supporting `AOEFTeamDeathmatchGameMode`, `AOEFFreeForAllGameMode`, `AOEFCaptureTheFlagGameMode`, and `AOEFObjectiveControlGameMode`.

## 8. Detailed Implementation Steps
1. `[PLANNED]` Block out `L_EuropeanVillage` geometry and collision volumes.
2. `[PLANNED]` Place 8+ `APlayerStart` (`PlayerStartTag="Allied"`) and 8+ `APlayerStart` (`PlayerStartTag="Axis"`).
3. `[PLANNED]` Place 2 `AOEFFlagActor`s and 3 `AOEFObjectiveZone`s (`Alpha`, `Bravo`, `Charlie`).
4. `[PLANNED]` Configure lighting, `NavMeshBoundsVolume`, and `PostProcessVolume`.

## 9. Required Files and Classes
- `[PLANNED]`: `/Game/Maps/EuropeanVillage/L_EuropeanVillage.umap`
- Existing C++: `AOEFMatchGameModeBase`, `AOEFFlagActor`, `AOEFObjectiveZone`

## 10. Unreal Engine Configuration
Listed in `DefaultGame.ini` `+MapsToCook` and `DefaultEngine.ini` `EditorStartupMap`.

## 11. Dependencies
Original/licensed architectural meshes and PBR materials.

## 12. Integration Requirements
Must pass `AOEFMatchGameModeBase::FindPlayerStart_Implementation` enemy-distance checks for 16 players.

## 13. Testing Strategy
16-player PIE/LAN stress test verifying spawn safety, collision, and 60+ FPS.

## 14. Acceptance Criteria
- Playable end-to-end in TDM, FFA, CTF, and Objective Control with 2–16 players.

## 15. Potential Risks
Unbounded sightlines causing GPU overdraw or spawn-camping.

## 16. Common Failure Scenarios
Missing `PlayerStartTag` causing players to spawn at `(0,0,0)`.

## 17. Rollback Strategy
Restore previous `.umap` revision from Git LFS.

## 18. Documentation Updates
`Docs/MAP_DESIGN_DOCUMENT.md`, `Docs/Checklists/MAP_CHECKLIST.md`.

## 19. Deliverables
Playable `L_EuropeanVillage` (`NOT_STARTED`).

## 20. Definition of Done
Verified playable in 16-player LAN match at 60+ FPS.
