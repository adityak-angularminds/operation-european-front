# PHASE 02 — Core Architecture

## 1. Phase Overview
Implement the core Unreal Engine framework classes (`GameInstance`, `GameMode`, `GameState`, `PlayerController`, `PlayerState`, `Character`) and shared types.

## 2. Objectives
- Establish clean class boundaries and modular C++ folders.
- Define shared enums/structs in `OEFTypes.h`.

## 3. Scope
Base C++ classes in `Systems/`, `GameModes/`, `Teams/`, and `Characters/`.

## 4. Out of Scope
Full weapon combat, UMG widgets, and map geometry.

## 5. Prerequisites
Phase 01 Project Foundation.

## 6. Required Agents
- `02_GAME_ARCHITECT_AGENT`, `04_MULTIPLAYER_AGENT`, `03_GAMEPLAY_AGENT`

## 7. Technical Architecture
```mermaid
classDiagram
    UGameInstance <|-- UOEFGameInstance
    AGameModeBase <|-- AOEFGameModeBase
    AGameStateBase <|-- AOEFGameStateBase
    APlayerState <|-- AOEFPlayerState
    APlayerController <|-- AOEFPlayerController
    ACharacter <|-- AOEFCharacter
```

## 8. Detailed Implementation Steps
1. Create `OEFTypes.h` (`EOEFTeam`, `EOEFGameModeType`, `EOEFMatchPhase`, `EOEFMovementState`).
2. Create `UOEFGameInstance`, `AOEFGameModeBase`, `AOEFGameStateBase`, `AOEFPlayerState`, `AOEFPlayerController`, `AOEFCharacter`.
3. Register default classes in `Config/DefaultEngine.ini` and `AOEFGameModeBase` constructor.

## 9. Required Files and Classes
- `UOEFGameInstance`, `AOEFGameModeBase`, `AOEFGameStateBase`, `AOEFPlayerState`, `AOEFPlayerController`, `AOEFCharacter`, `OEFTypes.h`

## 10. Unreal Engine Configuration
`GlobalDefaultGameMode=/Script/OperationEuropeanFront.OEFGameModeBase`, `GameInstanceClass=/Script/OperationEuropeanFront.OEFGameInstance`.

## 11. Dependencies
`Core`, `CoreUObject`, `Engine`, `NetCore`.

## 12. Integration Requirements
All gameplay, lobby, and UI systems inherit or bind to these base classes.

## 13. Testing Strategy
Compile Editor target in UE 5.4 and verify default classes spawn in an empty level.

## 14. Acceptance Criteria
- Base classes compile cleanly with zero circular dependencies.

## 15. Potential Risks
Putting UI or networking directly into `AOEFCharacter` or `AOEFGameModeBase`.

## 16. Common Failure Scenarios
Forgetting `DOREPLIFETIME` in `GetLifetimeReplicatedProps`.

## 17. Rollback Strategy
Revert individual class commits via Git.

## 18. Documentation Updates
`Docs/TECHNICAL_ARCHITECTURE.md`, `TECHNICAL_DECISIONS.md`.

## 19. Deliverables
Core C++ class hierarchy compiled cleanly in UE 5.4.0 (`Linux Development`) and verified headless (`COMPLETED` for Linux Editor target).

### Static Audit Results (2026-12-30)
- **Header Dependency Graph:** 28 headers checked, **0 circular dependencies**.
- **Generated Headers & Macros:** All `UCLASS`/`USTRUCT`/`UENUM` headers include `.generated.h` last, `#pragma once`, and valid `GENERATED_BODY()`.
- **Replication Coverage:** All 9 replicated classes verified — every `UPROPERTY(Replicated / ReplicatedUsing)` has a matching `DOREPLIFETIME` / `DOREPLIFETIME_CONDITION` entry and `UFUNCTION()` `OnRep_` callback.
- **Default Class Registration:** Verified in `Config/DefaultEngine.ini` (`GameInstanceClass`, `GlobalDefaultGameMode`, `GlobalDefaultServerGameMode`) and `AOEFGameModeBase` constructor (`GameStateClass`, `PlayerStateClass`, `PlayerControllerClass`, `DefaultPawnClass`).
- **IWYU & Null-Safety Tightening:** Added forward declarations `class APlayerController;` (`OEFInputDeviceSubsystem.h`) and `class UNetDriver;` (`OEFSessionSubsystem.h`), and guarded `GetWorld()` before `ServerTravel` (`OEFLobbyGameMode.cpp`).
- **UHT Fix:** Fixed `BlueprintWriteWrite` → `BlueprintReadWrite` typo in `OEFPlayerController.h:84`.

### UE 5.4.0 Build & Verification Results (2026-12-30)
- **Engine:** `/home/am-pc-16/Downloads/Linux_Unreal_Engine_5.4.0` (`5.4.0-33043543`, bundled `v22_clang-16.0.6`).
- **Editor Build:** `OperationEuropeanFrontEditor Linux Development` — **36/36 actions succeeded, 0 errors, 0 warnings** (`91.69s`), producing `libUnrealEditor-OperationEuropeanFront.so`.
- **Headless Editor Load (`UnrealEditor-Cmd -nullrhi -ExecCmds="QUIT_EDITOR"`):** Exit code `0`, clean startup/shutdown.
- **Headless Empty-Level Game Run (`/Engine/Maps/Entry -game -nullrhi -ExecCmds="quit"`):** Exit code `0`; verified `OnlineSubsystemNull` created, `UOEFGameInstance` initialized & shut down, `OEFGameModeBase` loaded, `OEFPlayerController_0` spawned & logged out, and `PostLogin` assigned team `1` (`Allied`).
- **Non-blocking findings logged:** `DefaultGame.ini` `ProjectID` failed `LoadConfig` import (`KI-005`), and `L_EuropeanVillage.umap` does not exist yet (Phase 11). `Win64`/`Mac` builds remain unavailable on this Linux host.

## 20. Definition of Done
Compiled cleanly and verified in Unreal Engine 5.4.0 (`Linux Development`) — **MET**. (Windows/macOS cross-OS builds remain tracked under Phase 16 / Phase 20.)
