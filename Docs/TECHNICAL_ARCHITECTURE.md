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
    AGameModeBase <|-- AOEFGameModeBase
    AGameStateBase <|-- AOEFGameStateBase
    APlayerState <|-- AOEFPlayerState
    APlayerController <|-- AOEFPlayerController
    ACharacter <|-- AOEFCharacter

    UOEFGameInstance *-- UOEFSessionSubsystem : owns
    AOEFGameModeBase --> AOEFGameStateBase : updates
    AOEFGameModeBase --> AOEFPlayerState : assigns team
    AOEFPlayerController --> AOEFCharacter : possesses
    AOEFCharacter *-- USpringArmComponent : CameraBoom
    AOEFCharacter *-- UCameraComponent : FollowCamera
    AOEFCharacter *-- UOEFThirdPersonCameraComponent : ThirdPersonCamera
    AOEFCharacter *-- UOEFCharacterMovementComponent : Movement
    UAnimInstance <|-- UOEFAnimInstance
```

## 3. Implemented Third-Person Character & Camera Modules (Phase 3–4 C++)
- `UOEFCharacterMovementComponent`: Network-predicted `UCharacterMovementComponent` with `FSavedMove_OEF` compressed flags (`FLAG_Custom_0` Sprint, `FLAG_Custom_1` Tactical Walk, `FLAG_Custom_2` Aiming), crouch/jump support, and smooth rotation (`FreeRotationRate` vs `AimRotationRate`).
- `UOEFThirdPersonCameraComponent`: Modular shoulder camera controller handling adjustable arm length (`180–420 cm`), right/left shoulder switching, crouch offset, ADS/sprint FOV smoothing, and `ECC_Camera` collision probing, disabling its tick automatically when settled.
- `UOEFAnimInstance`: Exposes `GroundSpeed`, `Direction`, `bIsInAir`, `bIsCrouching`, `bIsSprinting`, `bIsWalking`, `bIsAiming`, `AimPitch`, `AimYaw`, and `MovementState` to `ABP_OEFCharacter`.

## 4. Implemented Combat, Health & Team Deathmatch Systems (Phase 5 & 10 C++)
- `UOEFHealthComponent`: Server-authoritative health (`CurrentHealth`, `MaxHealth`, `bIsDead`) bound to `OnTakeAnyDamage`, broadcasting `OnHealthChanged` and `OnDeath` across clients.
- `AOEFWeaponBase` & `FOEFWeaponConfig`: Data-driven fictionalized WWII weapon configuration separated from server-authoritative magazine/reserve ammo and reload state.
- `UOEFCombatComponent`: Replicated weapon inventory (`EquippedWeapons`, `CurrentWeapon`), weapon switching, server-validated hitscan firing (`ServerFire` with fire-rate check, headshot multiplier, friendly-fire prevention), and reload timer.
- `AOEFTeamDeathmatchGameMode` & `AOEFGameStateBase`: Team-tagged `PlayerStart` spawning (`Allied` / `Axis`), 1-second server match timer, kill/death/score tracking, sorted scoreboard (`GetSortedScoreboard`), respawn timer, and `PostMatch` winner announcement (`WinningTeam`, `OnMatchEnded`).

## 5. Cross-Platform Isolation & Version Compatibility
- See [Docs/CrossPlatform/CROSS_PLATFORM_ARCHITECTURE.md](file:///home/am-pc-16/Downloads/MOH/OperationEuropeanFront/Docs/CrossPlatform/CROSS_PLATFORM_ARCHITECTURE.md) for RHI isolation (`Config/Windows`, `Config/Linux`, `Config/Mac`) and `OEFVersionInfo.h` protocol/content version enforcement.

## 6. Planned Component Expansion (Remaining UI & Polish)
- `UOEFHealthComponent` (ActorComponent): Server-authoritative health, damage intake, death/respawn events.
- `UOEFCombatComponent` (ActorComponent): Weapon equipping, firing rate, recoil, server hit validation.
- `UOEFInventoryComponent` (ActorComponent): Primary/secondary weapon slots and reserve ammo.
- `UOEFCameraComponent` / SpringArm controller: Shoulder switching, adjustable distance, FOV/ADS interpolation.
- `UOEFTeamManager` / `UOEFScoreboardManager` / `UOEFMatchManager`: Subsystems/components for team balancing, scoreboard sorting, and match phase transitions.

## 4. Replication Strategy
| Class | Replicated Properties | Authority |
| :--- | :--- | :--- |
| `AOEFGameStateBase` | `MatchPhase`, `AlliedScore`, `AxisScore`, `RemainingMatchTime` | Server |
| `AOEFPlayerState` | `Team`, `bIsReady`, `Kills`, `Deaths` | Server |
| `AOEFCharacter` | Movement (via `UCharacterMovementComponent`), Health, Active Weapon | Server |
