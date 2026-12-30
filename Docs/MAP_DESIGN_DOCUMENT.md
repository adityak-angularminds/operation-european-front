# Map Design Document

All 4 maps are original WWII-inspired multiplayer arenas supporting **2–16 players** across all 4 game modes (`Team Deathmatch`, `Free For All`, `Capture The Flag`, `Objective Control`), using original or properly licensed assets only.

> [!NOTE]
> Binary `.umap` level files must be authored inside **Unreal Editor 5.4** (not installed in this Linux workspace). Map-loading, game-mode URL routing (`?listen?game=...`), enemy-aware spawn selection (`AOEFMatchGameModeBase`), `AOEFFlagActor`, and `AOEFObjectiveZone` are implemented in C++.

## 1. Map Overview & Capacity

| Map | Asset Path | Capacity | Priority | Theme & Combat Style |
| :--- | :--- | :--- | :--- | :--- |
| **European Village** | `/Game/Maps/EuropeanVillage/L_EuropeanVillage` | 2–16 | **P0 (First Playable)** | Cobblestone streets, damaged stone cottages, central fountain square, flanking alleys |
| **Forest Battlefield** | `/Game/Maps/ForestBattlefield/L_ForestBattlefield` | 2–16 | P1 | Dense woodland, elevation ridges, timber bunkers, field camp |
| **Destroyed City** | `/Game/Maps/DestroyedCity/L_DestroyedCity` | 2–16 | P1 | Ruined urban blocks, rubble barricades, multi-story shells |
| **Military Base** | `/Game/Maps/MilitaryBase/L_MilitaryBase` | 2–16 | P1 | Barracks, watchtowers, supply depots, symmetric courtyards |

## 2. Priority Map: European Village (`L_EuropeanVillage`) Blueprint & Greybox Spec
- **Playable Footprint:** ~140m × 110m (3-lane layout: West Courtyard, Central Town Square, East Orchard/Alley).
- **Required Actors per Map (16-Player Support):**
  - `8+` `APlayerStart` with `PlayerStartTag = "Allied"` (West/South-West perimeter).
  - `8+` `APlayerStart` with `PlayerStartTag = "Axis"` (East/North-East perimeter).
  - `2` `AOEFFlagActor` instances (`OwningTeam = Allied` and `Axis`) placed at opposing team bases for CTF.
  - `3` `AOEFObjectiveZone` instances (`Alpha`, `Bravo`, `Charlie`) along the central square and flank lanes for Objective Control.
  - `ALightmassImportanceVolume` / `APostProcessVolume` + `NavMeshBoundsVolume` covering the arena.

## 3. Optimized Multiplayer Spawn System (`AOEFMatchGameModeBase`)
- `FindPlayerStart_Implementation` filters `APlayerStart` actors by `PlayerStartTag` (`Allied` / `Axis` for team modes, all starts for Free For All).
- Evaluates `ComputeMinDistanceToEnemies()` for every candidate spawn and selects the spawn point furthest from active enemy pawns to prevent spawn-camping across all 16 player slots.

## 4. Map-Loading & GameMode Routing (`AOEFLobbyGameMode`)
`HandleHostStartMatch` builds a seamless `ServerTravel` URL combining the selected map path and GameMode class:
- TDM: `?game=/Script/OperationEuropeanFront.OEFTeamDeathmatchGameMode`
- FFA: `?game=/Script/OperationEuropeanFront.OEFFreeForAllGameMode`
- CTF: `?game=/Script/OperationEuropeanFront.OEFCaptureTheFlagGameMode`
- OBJ: `?game=/Script/OperationEuropeanFront.OEFObjectiveControlGameMode`

## 5. Performance & Lighting Optimization
- Target 60+ FPS on Windows 10/11 DX12/DX11 with 16 simultaneous players.
- Use Nanite for static stone/rubble geometry where supported, aggressive LODs for foliage in `ForestBattlefield`, and culled sightlines via building placement and distance fog.
