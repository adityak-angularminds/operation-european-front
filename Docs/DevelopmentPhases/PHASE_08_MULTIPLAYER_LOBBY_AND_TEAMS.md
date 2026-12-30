# PHASE 08 — Multiplayer Lobby and Teams

## 1. Phase Overview
Implement the server-authoritative multiplayer lobby supporting player lists, team selection/balancing, ready status, host-only settings/start, and seamless travel.

## 2. Objectives
- Enforce `MaxPlayers` (2–16) and host-only authority.
- Replicate lobby settings and player readiness to all clients.

## 3. Scope
`AOEFLobbyGameMode`, `AOEFLobbyGameState`, `AOEFPlayerState`, `AOEFPlayerController` lobby RPCs.

## 4. Out of Scope
Lobby UMG widget layout (Phase 10).

## 5. Prerequisites
Phase 07 LAN Discovery and Sessions.

## 6. Required Agents
- `04_MULTIPLAYER_AGENT`, `08_UI_UX_AGENT`

## 7. Technical Architecture
`AOEFLobbyGameMode` validates `IsHostController()` on `HandleHostUpdateSettings` and `HandleHostStartMatch`, then calls `ServerTravel(<MapPath>?listen?game=<ModeClass>)`.

## 8. Detailed Implementation Steps
1. Implement `AOEFLobbyGameState` replicating server name, map, mode, max players, duration, auto-balance, and `bAllPlayersReady`.
2. Implement `AOEFLobbyGameMode` (`PreLogin`, `PostLogin`, `Logout`, `HandleSetPlayerReady`, `HandleRequestTeamSwitch`, `HandleHostUpdateSettings`, `HandleHostStartMatch`).
3. Wire `ServerSetReadyStatus`, `ServerRequestTeamSwitch`, `ServerHostUpdateLobbySettings`, and `ServerHostStartMatch` on `AOEFPlayerController`.

## 9. Required Files and Classes
- `AOEFLobbyGameMode`, `AOEFLobbyGameState`, `AOEFPlayerState`, `AOEFPlayerController`

## 10. Unreal Engine Configuration
`L_Lobby` map (`[PLANNED]`) configured with `AOEFLobbyGameMode` override.

## 11. Dependencies
`UOEFSessionSubsystem`.

## 12. Integration Requirements
`AOEFLobbyGameState::OnLobbyStateUpdated` drives Lobby UMG widget refreshes.

## 13. Testing Strategy
Verify non-host clients cannot change map/mode or start match; verify auto-balance and ready updates on join/leave.

## 14. Acceptance Criteria
- Host-only controls enforced server-side; seamless travel launches selected map and mode.

## 15. Potential Risks
Client desync if `AddPlayerState`/`RemovePlayerState` doesn't notify `OnLobbyStateUpdated`.

## 16. Common Failure Scenarios
Missing `L_Lobby` `.umap` preventing `OpenLevel` on host.

## 17. Rollback Strategy
Revert `OEFLobbyGameMode.*` / `OEFLobbyGameState.*`.

## 18. Documentation Updates
`Docs/NETWORKING_DOCUMENTATION.md`, `Docs/UI_UX_DOCUMENT.md`.

## 19. Deliverables
Lobby GameMode & GameState (`REVIEW_REQUIRED`).

## 20. Definition of Done
Verified in multi-client PIE lobby-to-match transition.
