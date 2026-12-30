# PHASE 14 — Additional Maps

## 1. Phase Overview
Build the remaining three original WWII-inspired maps: **Forest Battlefield**, **Destroyed City**, and **Military Base**, each supporting 2–16 players across all 4 GameModes.

## 2. Objectives
- Author `L_ForestBattlefield`, `L_DestroyedCity`, and `L_MilitaryBase` using original/licensed assets.
- Equip every map with 16+ `PlayerStart`s, CTF flags, Objective zones, and optimized lighting/LODs.

## 3. Scope
`[PLANNED]` `/Game/Maps/{ForestBattlefield,DestroyedCity,MilitaryBase}/*.umap`.

## 4. Out of Scope
`L_EuropeanVillage` (Phase 11).

## 5. Prerequisites
Phase 11 First Multiplayer Map.

## 6. Required Agents
- `07_MAP_ENVIRONMENT_AGENT`, `09_AUDIO_VFX_AGENT`, `10_QA_TESTING_AGENT`

## 7. Technical Architecture
Consistent `PlayerStartTag` (`Allied` / `Axis`), `AOEFFlagActor`, and `AOEFObjectiveZone` conventions across all maps.

## 8. Detailed Implementation Steps
1. `[PLANNED]` Build `L_ForestBattlefield` (foliage LODs, elevation ridges, field camp).
2. `[PLANNED]` Build `L_DestroyedCity` (ruined urban blocks, rubble cover, interior sightlines).
3. `[PLANNED]` Build `L_MilitaryBase` (barracks, watchtowers, depots, symmetric courtyards).
4. `[PLANNED]` Verify `+MapsToCook` paths in `Config/DefaultGame.ini` match exact `.umap` names.

## 9. Required Files and Classes
- `[PLANNED]`: `/Game/Maps/ForestBattlefield/L_ForestBattlefield.umap`, `/Game/Maps/DestroyedCity/L_DestroyedCity.umap`, `/Game/Maps/MilitaryBase/L_MilitaryBase.umap`

## 10. Unreal Engine Configuration
Verify `ResolveMapTravelPath` in `AOEFLobbyGameMode` matches all 4 map paths.

## 11. Dependencies
Original/licensed foliage, urban rubble, and military prop packs.

## 12. Integration Requirements
All 4 maps selectable in Host Menu and Lobby.

## 13. Testing Strategy
16-player performance & spawn sweep on each map across Low–Epic presets.

## 14. Acceptance Criteria
- All 4 maps cook cleanly and sustain 60+ FPS with 16 players.

## 15. Potential Risks
Dense foliage overdraw in `ForestBattlefield` hurting Steam Deck / Low-spec FPS.

## 16. Common Failure Scenarios
Map cooking failure due to mismatched path in `DefaultGame.ini`.

## 17. Rollback Strategy
Exclude unstable map from `+MapsToCook` until fixed.

## 18. Documentation Updates
`Docs/MAP_DESIGN_DOCUMENT.md`, `Docs/Checklists/MAP_CHECKLIST.md`.

## 19. Deliverables
3 additional playable maps (`NOT_STARTED`).

## 20. Definition of Done
All 4 maps tested across all 4 GameModes.
