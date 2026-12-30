# PHASE 20 — Packaging and Release

## 1. Phase Overview
Cook, package, version, and verify final Shipping releases for **Windows 10/11 (`Win64`)**, **Linux (`Linux`)**, and **macOS (`Mac`)**.

## 2. Objectives
- Produce clean `Shipping` packages via `RunUAT BuildCookRun`.
- Verify `OEFVersionInfo.h` matches across all release archives.

## 3. Scope
Packaging, release notes, installation docs, and final smoke tests.

## 4. Out of Scope
Creating fake executables or shipping untested builds.

## 5. Prerequisites
Phase 19 QA and Regression Testing.

## 6. Required Agents
- `11_BUILD_RELEASE_AGENT`, `01_PROJECT_MANAGER_AGENT`, `12_DOCUMENTATION_AGENT`

## 7. Technical Architecture
`RunUAT BuildCookRun -cook -allmaps -build -stage -pak -archive` per target platform.

## 8. Detailed Implementation Steps
1. Finalize `OEFVersionInfo.h` (`GameVersion`, `ProtocolVersion`, `ContentVersion`) and `DefaultGame.ini` `ProjectVersion`.
2. Build & archive `Win64`, `Linux`, and `Mac` Shipping packages.
3. Smoke-test each archive on a clean machine (no UE5 Editor installed).
4. Finalize `RELEASE_NOTES.md`, `CHANGELOG.md`, and `Docs/Checklists/RELEASE_CHECKLIST.md`.

## 9. Required Files and Classes
- `OEFVersionInfo.h`, `Config/DefaultGame.ini`, `RELEASE_NOTES.md`, `Docs/Checklists/RELEASE_CHECKLIST.md`

## 10. Unreal Engine Configuration
`BuildConfiguration=PPBC_Shipping`, `UsePakFile=True`, `bUseIoStore=True`.

## 11. Dependencies
Windows, Linux, and macOS build hosts with UE 5.4.

## 12. Integration Requirements
All checklists in `Docs/Checklists/` must be checked off.

## 13. Testing Strategy
Fresh-install smoke test + 2-player LAN sanity check on final archives.

## 14. Acceptance Criteria
- Clean Shipping builds launch and connect across Windows, Linux, and macOS without internet.

## 15. Potential Risks
Missing VC++ Redistributable (`IncludePrerequisites=True` mitigates on Windows) or missing `+MapsToCook` entries.

## 16. Common Failure Scenarios
Packaged build fails to travel to a map omitted from `+MapsToCook`.

## 17. Rollback Strategy
Tag previous stable release commit and rebuild.

## 18. Documentation Updates
`RELEASE_NOTES.md`, `CHANGELOG.md`, `DEVELOPMENT_STATUS.md`, `PHASE_TRACKER.md`.

## 19. Deliverables
Verified `Win64`, `Linux`, and `Mac` Shipping builds (`BLOCKED` — awaiting toolchains).

## 20. Definition of Done
All 20 phases `COMPLETED` and release verified.
