# Changelog

All notable changes to **Operation: European Front** are documented in this file.

## [0.2.0-crossplatform] - 2026-12-30
### Added
- **Universal Gamepad & Controller Support:**
  - Added `UOEFInputSettingsSave` / `FOEFControllerSettings` for local persistence of deadzones, horizontal/vertical/aim sensitivities, invert-Y, vibration, layouts, and aim assist.
  - Added `UOEFInputDeviceSubsystem` for `IPlatformInputDeviceMapper` connect/disconnect detection, automatic KBM/Gamepad prompt switching, and event-based `PlayDynamicForceFeedback` vibration.
  - Integrated deadzones, sensitivities, and weapon/reload vibration into `AOEFPlayerController`, `AOEFCharacter`, and `UOEFCombatComponent`.
  - Created `Docs/ControllerSupport/` (`CONTROLLER_COMPATIBILITY.md`, `CONTROLLER_SETUP_GUIDE.md`, `INPUT_MAPPING.md`, `CONTROLLER_TESTING.md`, `CONTROLLER_TROUBLESHOOTING.md`).
- **Cross-Platform Multiplayer Support (Windows, Linux, macOS, Steam Deck):**
  - Updated `OperationEuropeanFront.uproject` `TargetPlatforms` to `Windows`, `Linux`, `Mac` and added per-platform RHI configs (`Config/Windows`, `Config/Linux`, `Config/Mac`).
  - Added `OEFVersionInfo.h` (`GameVersion`, `ProtocolVersion`, `ContentVersion`) and enforced version checks in `UOEFSessionSubsystem` and `AOEFGameModeBase::PreLogin`.
  - Added `HostPlatform` metadata, session expiration (`GetActiveDiscoveredSessions`), and `GamepadLookSensitivity` in `AOEFPlayerController`.
  - Created all 10 cross-platform guides in `Docs/CrossPlatform/`.

## [0.1.0-alpha] - 2026-12-30
### Added
- **All 4 Game Modes & Map-Loading Infrastructure (C++):**
  - Extracted `AOEFMatchGameModeBase` with enemy-aware spawn selection (`ComputeMinDistanceToEnemies`), shared match timer, and respawn queue.
  - Added `AOEFFreeForAllGameMode`, `AOEFCaptureTheFlagGameMode` + `AOEFFlagActor`, and `AOEFObjectiveControlGameMode` + `AOEFObjectiveZone`.
  - Updated `AOEFLobbyGameMode::HandleHostStartMatch` with `?game=` routing for TDM, FFA, CTF, and Objective Control across all 4 maps.
- **Multiplayer Gameplay & Team Deathmatch (C++):**
  - Added `UOEFHealthComponent`, `AOEFWeaponBase`, `FOEFWeaponConfig`, and `UOEFCombatComponent` for server-authoritative hitscan combat, weapon switching, ammo, reloading, and death.
  - Added `AOEFTeamDeathmatchGameMode` with team-tagged `PlayerStart` spawning, 1-second match timer, kill/death/score tracking, 4-second respawn timer, and `PostMatch` winner results.
  - Added `GetSortedScoreboard`, `KillLimit`, `WinningTeam`, and `OnMatchEnded` to `AOEFGameStateBase`.
- **LAN Multiplayer & Lobby Infrastructure (C++):**
  - Upgraded `UOEFSessionSubsystem` with `EOEFConnectionState`, `OnConnectionStatusChanged` status messages, async destroy-before-create handling, IPv4 validation, 15-second direct-IP timeout timer, and `GEngine` `OnNetworkFailure`/`OnTravelFailure` recovery.
  - Added `AOEFLobbyGameMode` and `AOEFLobbyGameState` for server-authoritative lobby capacity enforcement, host-only settings/start validation, ready-state tracking, and seamless `ServerTravel`.
  - Added lobby & status RPCs on `AOEFPlayerController` and `AOEFPlayerState`.
- **Third-Person Character & Camera C++ System:**
  - `UOEFCharacterMovementComponent` with `FSavedMove_OEF` network prediction for Walking, Running, Sprinting, Crouching, Jumping, and smooth rotation.
  - `UOEFThirdPersonCameraComponent` for adjustable camera distance, shoulder switching, camera collision, and smooth FOV/offset transitions.
  - `UOEFAnimInstance` C++ base class exposing locomotion and aim-offset state to Animation Blueprints.
  - Enhanced Input bindings and replicated movement/aiming states in `AOEFCharacter` and `AOEFPlayerController`.
  - [Docs/CHARACTER_BLUEPRINT_SETUP.md](file:///home/am-pc-16/Downloads/MOH/OperationEuropeanFront/Docs/CHARACTER_BLUEPRINT_SETUP.md) for placeholder UE5 assets.
- Initial Unreal Engine 5.4 project descriptor (`OperationEuropeanFront.uproject`) with `OnlineSubsystem`, `OnlineSubsystemNull`, `OnlineSubsystemUtils`, and `EnhancedInput` enabled.
- Engine, Game, Input, and Scalability configuration files (`Config/`).
- Build targets for Game (`OperationEuropeanFrontTarget`), Editor (`OperationEuropeanFrontEditorTarget`), and future Dedicated Server (`OperationEuropeanFrontServerTarget`).
- Core C++ architectural foundation: `UOEFGameInstance`, `UOEFSessionSubsystem`, `AOEFGameModeBase`, `AOEFGameStateBase`, `AOEFPlayerState`, `AOEFPlayerController`, `AOEFCharacter`, and `OEFTypes.h`.
- Complete `/Docs` documentation suite (16 documents) and root tracking files.
