# PHASE 01 — Project Foundation

## 1. Phase Overview
Establish the Unreal Engine 5.4 C++ project descriptor, build targets, module rules, directory hierarchy, and baseline `.ini` configurations.

## 2. Objectives
- Create `OperationEuropeanFront.uproject` for `Windows`, `Linux`, and `Mac`.
- Configure Game, Editor, and Dedicated Server `.Target.cs` files.
- Create modular `Config/`, `Content/`, `Source/`, `Docs/`, `Tests/`, and `Tools/` directories.

## 3. Scope
`.uproject`, `.Target.cs`, `Build.cs`, module entry `.h/.cpp`, and `Config/*.ini`.

## 4. Out of Scope
Gameplay logic, UMG widgets, and binary `.umap` levels.

## 5. Prerequisites
Phase 00 Environment Audit.

## 6. Required Agents
- `02_GAME_ARCHITECT_AGENT`, `11_BUILD_RELEASE_AGENT`, `01_PROJECT_MANAGER_AGENT`

## 7. Technical Architecture
Single primary runtime module `OperationEuropeanFront` with `OnlineSubsystem`, `OnlineSubsystemNull`, `OnlineSubsystemUtils`, and `EnhancedInput` plugins enabled.

## 8. Detailed Implementation Steps
1. Create `OperationEuropeanFront.uproject` with `EngineAssociation: "5.4"`.
2. Create `OperationEuropeanFront.Target.cs`, `OperationEuropeanFrontEditor.Target.cs`, and `OperationEuropeanFrontServer.Target.cs`.
3. Configure `DefaultEngine.ini`, `DefaultGame.ini`, `DefaultInput.ini`, `DefaultScalability.ini`, and per-platform `Config/{Windows,Linux,Mac}`.

## 9. Required Files and Classes
- `OperationEuropeanFront.uproject`, `Source/OperationEuropeanFront/OperationEuropeanFront.Build.cs`, `OperationEuropeanFront.h/.cpp`

## 10. Unreal Engine Configuration
`DefaultPlatformService=Null`, `DefaultPlayerInputClass=/Script/EnhancedInput.EnhancedPlayerInput`.

## 11. Dependencies
Unreal Engine 5.4 UBT for compilation.

## 12. Integration Requirements
Foundation for all subsequent C++ phases.

## 13. Testing Strategy
Verify `.uproject` JSON validity and generate IDE project files on a UE 5.4 workstation.

## 14. Acceptance Criteria
- All target files, module files, and config `.ini` files exist and are properly structured.

## 15. Potential Risks
Missing plugin declarations causing linker errors in later phases.

## 16. Common Failure Scenarios
Engine version mismatch when opening `.uproject`.

## 17. Rollback Strategy
Revert `.uproject` or `Config/` changes via Git.

## 18. Documentation Updates
`README.md`, `Docs/INSTALLATION_GUIDE.md`, `Docs/Checklists/PROJECT_SETUP_CHECKLIST.md`.

## 19. Deliverables
Complete UE 5.4 project skeleton (`COMPLETED`).

## 20. Definition of Done
Project structure, plugins, and build targets configured cleanly.
