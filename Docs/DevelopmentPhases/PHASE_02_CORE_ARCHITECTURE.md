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
Core C++ class hierarchy (`REVIEW_REQUIRED` — pending UE 5.4 compile).

## 20. Definition of Done
Compiled cleanly and verified in Unreal Editor.
