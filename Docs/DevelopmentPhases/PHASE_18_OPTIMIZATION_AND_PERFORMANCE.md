# PHASE 18 — Optimization and Performance

## 1. Phase Overview
Profile and optimize CPU, GPU, memory, asset streaming, and network bandwidth for **16 simultaneous players** across Windows, Linux, macOS, and Steam Deck.

## 2. Objectives
- Sustain 60+ FPS on target Windows/Linux/macOS hardware with 16 players.
- Keep LAN replication bandwidth within `MaxClientRate=100000`.

## 3. Scope
Unreal Insights CPU/GPU/Net profiling, LODs, Nanite, texture streaming, Tick elimination.

## 4. Out of Scope
Visual downgrades that break gameplay readability.

## 5. Prerequisites
Phases 14, 15, 17.

## 6. Required Agents
- `07_MAP_ENVIRONMENT_AGENT`, `09_AUDIO_VFX_AGENT`, `10_QA_TESTING_AGENT`, `02_GAME_ARCHITECT_AGENT`

## 7. Technical Architecture
Zero unnecessary `Tick` in C++/Blueprints; `NetDormancy` and `COND_SkipOwner` replication optimization.

## 8. Detailed Implementation Steps
1. Run `stat unit`, `stat net`, and Unreal Insights with 16 players (or simulated bots/clients) on all 4 maps.
2. Tune `LOD`s, `CullDistanceVolume`s, and Virtual Shadow Map / Lumen scalability fallbacks.
3. Verify `UOEFThirdPersonCameraComponent` tick remains disabled when idle.

## 9. Required Files and Classes
- `Config/DefaultScalability.ini`, `Config/DefaultEngine.ini`, all `.umap` levels

## 10. Unreal Engine Configuration
Verify `NetServerMaxTickRate=60`, `LanServerMaxTickRate=60`.

## 11. Dependencies
All 4 maps and 16-player test environment.

## 12. Integration Requirements
Results logged in `Docs/Checklists/PERFORMANCE_CHECKLIST.md`.

## 13. Testing Strategy
16-player combat benchmark on Low, Medium, High, and Epic presets.

## 14. Acceptance Criteria
- 60+ FPS on recommended hardware; <100 KB/s per client network usage.

## 15. Potential Risks
16-player Niagara/ragdoll spikes during intense firefights.

## 16. Common Failure Scenarios
Accidental `bCanEverTick = true` in Blueprints or UMG `Tick` bindings.

## 17. Rollback Strategy
Revert aggressive LOD/culling changes if pop-in occurs.

## 18. Documentation Updates
`Docs/Checklists/PERFORMANCE_CHECKLIST.md`, `DEVELOPMENT_STATUS.md`.

## 19. Deliverables
Performance profiling report & tuned configs (`NOT_STARTED`).

## 20. Definition of Done
16-player performance targets verified on real hardware.
