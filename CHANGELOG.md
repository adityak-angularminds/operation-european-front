# Changelog

All notable changes to **Operation: European Front** are documented in this file.

## [0.2.0-crossplatform] - 2026-12-30
### Added
- **Phase 3 Character Hardening, Assets & Automated Tests:**
  - Moved third-person camera vertical height (`StandingVerticalOffset`/`CrouchingVerticalOffset`) to `CameraBoom->TargetOffset.Z` (pitch-independent) and gated `SprintFOV` on `bIsSprinting && !bIsCrouching && !bIsWalking && bIsMoving`.
  - Separated KBM and Gamepad input actions (`IA_MoveGamepad`, `IA_LookGamepad`, `IA_AimGamepad`) with framerate-independent gamepad turn rate (`GamepadLookTurnRateDegPerSec * DeltaSeconds`), analog trigger deadzone support, and zeroed `DefaultInput.ini` stick deadzones to eliminate double-deadzoning.
  - Resolved `Mouse Wheel` conflict by binding `IA_CameraZoom` to `=`/`-` and `D-Pad Up/Down` (reserving `Mouse Wheel` for Phase 5 weapon switching).
  - Removed unused legacy `ServerSetSprinting`/`ServerSetWalking`/`ServerSetAiming` RPCs; added `InputJumpStarted()` uncrouch-on-jump, `IsSprinting()` crouch/walk gating, death-time crouch/camera resets, and `!IsRunningDedicatedServer() && MeshComp->GetPhysicsAsset()` ragdoll guards.
  - Added and passed 4/4 `OEF.Phase03` UE 5.4 automation tests (`EXIT CODE: 0`) and reload-verified 15 `.uasset` files (`12 IA_*`, `IMC_OEFDefault` with 23 mappings, `BP_OEFCharacter`, `BP_OEFPlayerController`).
  - Set `UOEFCharacterMovementComponent` crouched half-height to `60.0f` (matching capsule radius `42.0f`) and synced server compressed flags back to `AOEFCharacter`.

### Fixed
- **Phase 2 Static Audit & Architecture Docs:**
  - Added missing IWYU forward declarations: `class APlayerController;` in `OEFInputDeviceSubsystem.h` and `class UNetDriver;` in `OEFSessionSubsystem.h`.
  - Added `GetWorld()` null check before `ServerTravel` in `AOEFLobbyGameMode::HandleHostStartMatch`.
  - Updated `Docs/TECHNICAL_ARCHITECTURE.md` (fixed duplicate section numbering, synced class diagram, implemented systems, and replication table across all 9 replicated classes).
  - Recorded Phase 2 static audit results in `Docs/DevelopmentPhases/PHASE_02_CORE_ARCHITECTURE.md`.
  - Fixed UHT typo `BlueprintWriteWrite` → `BlueprintReadWrite` in `OEFPlayerController.h:84`.
  - Compiled `OperationEuropeanFrontEditor` (`Linux Development`) with UE 5.4.0 (`v22_clang-16.0.6`, 36/36 actions, 0 errors/warnings) and verified default classes load and initialize cleanly in headless `/Engine/Maps/Entry` run (`Phase 02` marked `COMPLETED` for Linux UE 5.4.0).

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
  - [Docs/CHARACTER_BLUEPRINT_SETUP.md](Docs/CHARACTER_BLUEPRINT_SETUP.md) for placeholder UE5 assets.
- Initial Unreal Engine 5.4 project descriptor (`OperationEuropeanFront.uproject`) with `OnlineSubsystem`, `OnlineSubsystemNull`, `OnlineSubsystemUtils`, and `EnhancedInput` enabled.
- Engine, Game, Input, and Scalability configuration files (`Config/`).
- Build targets for Game (`OperationEuropeanFrontTarget`), Editor (`OperationEuropeanFrontEditorTarget`), and future Dedicated Server (`OperationEuropeanFrontServerTarget`).
- Core C++ architectural foundation: `UOEFGameInstance`, `UOEFSessionSubsystem`, `AOEFGameModeBase`, `AOEFGameStateBase`, `AOEFPlayerState`, `AOEFPlayerController`, `AOEFCharacter`, and `OEFTypes.h`.
- Complete `/Docs` documentation suite (16 documents) and root tracking files.
