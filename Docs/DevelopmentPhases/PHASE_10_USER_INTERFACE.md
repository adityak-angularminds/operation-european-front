# PHASE 10 — User Interface

## 1. Phase Overview
Build the military-themed UMG interface suite: Main Menu, LAN Menu, Host Menu, Server Browser, Multiplayer Lobby, Team Selection, In-Game HUD, Scoreboard, Pause Menu, and Settings.

## 2. Objectives
- Bind UMG widgets cleanly to `UOEFSessionSubsystem`, `AOEFLobbyGameState`, `AOEFGameStateBase`, and `UOEFInputDeviceSubsystem`.
- Ensure full Mouse, Keyboard, and Gamepad navigation with visible focus indicators.

## 3. Scope
`[PLANNED]` `Source/OperationEuropeanFront/UI/` C++ widget base classes (if needed) and `/Game/UI/WBP_*` UMG Blueprints.

## 4. Out of Scope
Embedding networking or damage logic inside UMG widgets.

## 5. Prerequisites
Phases 07, 08, 09.

## 6. Required Agents
- `08_UI_UX_AGENT`, `06_CONTROLLER_AGENT`, `04_MULTIPLAYER_AGENT`

## 7. Technical Architecture
UMG widgets act strictly as presentation views subscribing to subsystem/GameState delegates (`OnFindSessionsComplete`, `OnConnectionStatusChanged`, `OnLobbyStateUpdated`, `OnMatchEnded`, `OnActiveInputDeviceChanged`).

## 8. Detailed Implementation Steps
1. `[PLANNED]` Create `WBP_MainMenu`, `WBP_LANMenu`, `WBP_HostMenu`, `WBP_ServerBrowser`, `WBP_JoinByIP`.
2. `[PLANNED]` Create `WBP_Lobby` (player list, team buttons, ready button, host-only settings/start).
3. `[PLANNED]` Create `WBP_HUD` (health, ammo, team scores, timer, objective status), `WBP_Scoreboard`, `WBP_PauseMenu`, `WBP_Settings`.
4. `[PLANNED]` Configure `bIsFocusable = true` and explicit D-Pad navigation rules on all interactive controls.

## 9. Required Files and Classes
- `[PLANNED]`: `/Game/UI/WBP_MainMenu`, `WBP_LANMenu`, `WBP_HostMenu`, `WBP_ServerBrowser`, `WBP_Lobby`, `WBP_HUD`, `WBP_Scoreboard`, `WBP_PauseMenu`, `WBP_Settings`

## 10. Unreal Engine Configuration
Set `GameDefaultMap=/Game/Maps/L_MainMenu` to spawn `WBP_MainMenu`.

## 11. Dependencies
`UMG`, `Slate`, `SlateCore`, `UOEFSessionSubsystem`, `UOEFInputDeviceSubsystem`.

## 12. Integration Requirements
Must adapt button prompt icons dynamically when `OnActiveInputDeviceChanged` fires.

## 13. Testing Strategy
Verify every screen with Mouse+Keyboard and Gamepad-only navigation across 1080p and `1280×800` (Steam Deck).

## 14. Acceptance Criteria
- All 9 menus functional, mouse-free gamepad navigation works, live status/error messages visible.

## 15. Potential Risks
Focus loss when widgets are dynamically refreshed (`WBP_ServerBrowser` / `WBP_Lobby`).

## 16. Common Failure Scenarios
Non-host players seeing enabled Host Start button (must bind visibility/enabled to `AOEFPlayerState::IsHost()`).

## 17. Rollback Strategy
Revert `/Game/UI/` assets via Git/LFS.

## 18. Documentation Updates
`Docs/UI_UX_DOCUMENT.md`, `Docs/Checklists/UI_CHECKLIST.md`.

## 19. Deliverables
Complete UMG menu & HUD suite (`NOT_STARTED`).

## 20. Definition of Done
All menus tested with KBM and Gamepad in packaged builds.
