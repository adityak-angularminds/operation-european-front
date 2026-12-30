# Technical Architecture

## 1. Architectural Principles
- **Modular C++ Core + Blueprint Presentation:** Core networking, replication, combat authority, and state live in C++; UMG layouts, animation blueprints, and map-specific triggers live in Blueprints.
- **Server Authority:** Clients send input/intent via Server RPCs; the server validates hit detection, applies damage, updates health/scores, and replicates results.
- **Zero-Tick by Default:** Actors and components disable `bCanEverTick` unless strictly required; timers and event delegates drive match clocks, respawns, and UI updates.
- **Separation of Concerns:** Networking (`UOEFSessionSubsystem`) is strictly decoupled from UI widgets (`UIManager` / UMG).

## 2. Class & Component Hierarchy

```mermaid
classDiagram
    UGameInstance <|-- UOEFGameInstance
    UGameInstanceSubsystem <|-- UOEFSessionSubsystem
    ULocalPlayerSubsystem <|-- UOEFInputDeviceSubsystem
    USaveGame <|-- UOEFInputSettingsSave
    AGameModeBase <|-- AOEFGameModeBase
    AOEFGameModeBase <|-- AOEFLobbyGameMode
    AOEFGameModeBase <|-- AOEFMatchGameModeBase
    AOEFMatchGameModeBase <|-- AOEFTeamDeathmatchGameMode
    AOEFMatchGameModeBase <|-- AOEFFreeForAllGameMode
    AOEFMatchGameModeBase <|-- AOEFCaptureTheFlagGameMode
    AOEFMatchGameModeBase <|-- AOEFObjectiveControlGameMode
    AGameStateBase <|-- AOEFGameStateBase
    AOEFGameStateBase <|-- AOEFLobbyGameState
    APlayerState <|-- AOEFPlayerState
    APlayerController <|-- AOEFPlayerController
    ACharacter <|-- AOEFCharacter
    UCharacterMovementComponent <|-- UOEFCharacterMovementComponent
    UAnimInstance <|-- UOEFAnimInstance
    AActor <|-- AOEFWeaponBase
    AActor <|-- AOEFFlagActor
    AActor <|-- AOEFObjectiveZone

    UOEFGameInstance *-- UOEFSessionSubsystem : owns
    AOEFGameModeBase --> AOEFGameStateBase : updates
    AOEFGameModeBase --> AOEFPlayerState : assigns team
    AOEFPlayerController --> AOEFCharacter : possesses
    AOEFCharacter *-- USpringArmComponent : CameraBoom
    AOEFCharacter *-- UCameraComponent : FollowCamera
    AOEFCharacter *-- UOEFThirdPersonCameraComponent : ThirdPersonCamera
    AOEFCharacter *-- UOEFCharacterMovementComponent : Movement
    AOEFCharacter *-- UOEFHealthComponent : HealthComponent
    AOEFCharacter *-- UOEFCombatComponent : CombatComponent
```

## 3. Implemented Third-Person Character & Camera Modules (Phase 3–4 C++)
- `UOEFCharacterMovementComponent`: Network-predicted `UCharacterMovementComponent` with `FSavedMove_OEF` compressed flags (`FLAG_Custom_0` Sprint, `FLAG_Custom_1` Tactical Walk, `FLAG_Custom_2` Aiming), crouch/jump support, and smooth rotation (`FreeRotationRate` vs `AimRotationRate`).
- `UOEFThirdPersonCameraComponent`: Modular shoulder camera controller handling adjustable arm length (`180–420 cm`), right/left shoulder switching, crouch offset, ADS/sprint FOV smoothing, and `ECC_Camera` collision probing, disabling its tick automatically when settled.
- `UOEFAnimInstance`: Exposes `GroundSpeed`, `Direction`, `bIsInAir`, `bIsCrouching`, `bIsSprinting`, `bIsWalking`, `bIsAiming`, `AimPitch`, `AimYaw`, and `MovementState` to `ABP_OEFCharacter`.

## 4. Implemented Combat, Health, Game Modes & Input Systems (C++)
- `UOEFHealthComponent`: Server-authoritative health (`CurrentHealth`, `MaxHealth`, `bIsDead`) bound to `OnTakeAnyDamage`, broadcasting `OnHealthChanged` and `OnDeath` across clients.
- `AOEFWeaponBase` & `FOEFWeaponConfig`: Data-driven fictionalized WWII weapon configuration separated from server-authoritative magazine/reserve ammo and reload state.
- `UOEFCombatComponent`: Replicated weapon inventory (`EquippedWeapons`, `CurrentWeapon`), weapon switching, server-validated hitscan firing (`ServerFire` with fire-rate check, headshot multiplier, friendly-fire prevention), and reload timer.
- `AOEFMatchGameModeBase`: Shared base for all 4 match modes providing enemy-distance-aware `PlayerStart` spawning, 1-second server match timer, respawn queue, and `PostMatch` handling.
- `AOEFTeamDeathmatchGameMode`, `AOEFFreeForAllGameMode`, `AOEFCaptureTheFlagGameMode` (`AOEFFlagActor`), `AOEFObjectiveControlGameMode` (`AOEFObjectiveZone`): Server-authoritative mode rules and win conditions.
- `AOEFLobbyGameMode` & `AOEFLobbyGameState`: Lobby capacity checks, ready status, team switching, host-only settings/start validation, and seamless `ServerTravel` routing.
- `UOEFInputSettingsSave` & `UOEFInputDeviceSubsystem`: Persistent KBM/gamepad preferences, `IPlatformInputDeviceMapper` hot-plug detection, automatic prompt switching, and `PlayDynamicForceFeedback` vibration.

## 5. Cross-Platform Isolation & Version Compatibility
- See [Docs/CrossPlatform/CROSS_PLATFORM_ARCHITECTURE.md](CrossPlatform/CROSS_PLATFORM_ARCHITECTURE.md) for RHI isolation (`Config/Windows`, `Config/Linux`, `Config/Mac`) and `OEFVersionInfo.h` protocol/content version enforcement.

## 6. Planned Expansion (UI, Content & Optional Future Systems)
- UMG widgets (`Source/OperationEuropeanFront/UI/` and `Content/UI/`) binding to subsystem, `AOEFLobbyGameState`, and `AOEFGameStateBase` delegates.
- Binary Unreal Editor assets (`ABP_OEFCharacter`, Enhanced Input assets, weapon Blueprints, audio/VFX, and all `.umap` levels).
- Automated unit/functional tests in `Tests/`.

## 7. Replication Strategy
| Class | Replicated Properties | Authority |
| :--- | :--- | :--- |
| `AOEFGameStateBase` | `MatchPhase`, `AlliedScore`, `AxisScore`, `RemainingMatchTime`, `KillLimit`, `WinningTeam` (`OnRep_WinningTeam`) | Server |
| `AOEFLobbyGameState` | `LobbyServerName`, `SelectedMapName`, `SelectedGameMode`, `MaxPlayers`, `MatchDurationSeconds`, `bAutoBalanceTeams`, `bAllPlayersReady` (`OnRep_LobbySettings`) | Server |
| `AOEFPlayerState` | `Team`, `bIsReady`, `bIsHost` (`OnRep_LobbyInfo`), `Kills`, `Deaths`, `PlayerScore` | Server |
| `AOEFCharacter` | `bReplicatedSprinting`, `bReplicatedWalking`, `bReplicatedAiming` (`COND_SkipOwner`, `OnRep_ReplicatedAiming`); movement via `UOEFCharacterMovementComponent` | Server |
| `UOEFHealthComponent` | `CurrentHealth` (`OnRep_CurrentHealth`), `bIsDead` (`OnRep_IsDead`) | Server |
| `UOEFCombatComponent` | `EquippedWeapons`, `CurrentWeapon` (`OnRep_CurrentWeapon`), `CurrentWeaponIndex` | Server |
| `AOEFWeaponBase` | `CurrentAmmoInMag`, `CurrentReserveAmmo`, `bIsReloading` | Server |
| `AOEFFlagActor` | `FlagState`, `CarrierPawn` | Server |
| `AOEFObjectiveZone` | `OwningTeam`, `CaptureProgress` | Server |
