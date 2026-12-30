# PHASE 06 — Multiplayer Networking

## 1. Phase Overview
Establish server-authoritative UE5 replication, RPC architecture, connection/disconnect handling, and 60 Hz LAN net driver configuration for 2–16 players.

## 2. Objectives
- Configure `IpNetDriver` bandwidth and tick rates for 16 players.
- Implement `GEngine->OnNetworkFailure` and `OnTravelFailure` recovery.

## 3. Scope
`DefaultEngine.ini` net settings, `UOEFSessionSubsystem` failure hooks, `AOEFGameStateBase`, `AOEFPlayerState`, `AOEFGameModeBase`.

## 4. Out of Scope
External cloud matchmaking services.

## 5. Prerequisites
Phase 02 Core Architecture.

## 6. Required Agents
- `04_MULTIPLAYER_AGENT`, `02_GAME_ARCHITECT_AGENT`, `10_QA_TESTING_AGENT`

## 7. Technical Architecture
Server-authoritative Listen Server (`?listen`) with `IpNetDriver` (`MaxClientRate=100000`, `LanServerMaxTickRate=60`, `ConnectionTimeout=30.0`).

## 8. Detailed Implementation Steps
1. Configure `DefaultEngine.ini` (`[/Script/OnlineSubsystemUtils.IpNetDriver]` & `[/Script/Engine.GameNetworkManager]`).
2. Bind `OnNetworkFailure` and `OnTravelFailure` in `UOEFSessionSubsystem::Initialize`.
3. Enforce server-side `PreLogin` version checks (`OEFVersionInfo.h`) and `PostLogin`/`Logout` lifecycle.

## 9. Required Files and Classes
- `Config/DefaultEngine.ini`, `UOEFSessionSubsystem`, `AOEFGameModeBase`, `AOEFGameStateBase`, `AOEFPlayerState`

## 10. Unreal Engine Configuration
`bUseSeamlessTravel = true` on `AOEFGameModeBase`.

## 11. Dependencies
`OnlineSubsystem`, `OnlineSubsystemUtils`, `NetCore`.

## 12. Integration Requirements
Supports all 4 GameModes and cross-platform Windows/Linux/macOS clients.

## 13. Testing Strategy
PIE 2–4 player Listen Server test + simulated host disconnect and client timeout tests.

## 14. Acceptance Criteria
- Clean replication of movement, health, team, and scores; graceful return to `L_MainMenu` on host disconnect.

## 15. Potential Risks
Bandwidth saturation with 16 players if Tick-based RPCs are added.

## 16. Common Failure Scenarios
Firewall blocking UDP `7777`.

## 17. Rollback Strategy
Revert `DefaultEngine.ini` net settings or `OEFSessionSubsystem.*`.

## 18. Documentation Updates
`Docs/NETWORKING_DOCUMENTATION.md`, `Docs/Checklists/MULTIPLAYER_CHECKLIST.md`.

## 19. Deliverables
Replication & failure recovery C++ (`REVIEW_REQUIRED`).

## 20. Definition of Done
Verified in multi-client PIE and standalone local instances.
