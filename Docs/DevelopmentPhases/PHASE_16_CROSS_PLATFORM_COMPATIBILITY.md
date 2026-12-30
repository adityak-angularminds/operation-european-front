# PHASE 16 — Cross-Platform Compatibility

## 1. Phase Overview
Ensure Windows 10/11, Linux, macOS, and Steam Deck builds compile cleanly, render via appropriate RHIs, and interoperate in the same LAN match.

## 2. Objectives
- Isolate RHI configs (`Config/Windows`, `Config/Linux`, `Config/Mac`).
- Enforce `OEFVersionInfo.h` across all platforms and validate cross-OS LAN play.

## 3. Scope
`OperationEuropeanFront.uproject`, `Config/{Windows,Linux,Mac}/`, `OEFVersionInfo.h`, `Docs/CrossPlatform/*`.

## 4. Out of Scope
Assuming unsupported platforms or fabricating cross-OS builds in an environment lacking their SDKs.

## 5. Prerequisites
Phases 01, 07, 09.

## 6. Required Agents
- `05_CROSS_PLATFORM_AGENT`, `04_MULTIPLAYER_AGENT`, `11_BUILD_RELEASE_AGENT`

## 7. Technical Architecture
Platform-independent C++ gameplay/networking + per-platform `.ini` RHI overrides (DX12/DX11, Vulkan, Metal).

## 8. Detailed Implementation Steps
1. Maintain `TargetPlatforms: ["Windows", "Linux", "Mac"]` in `.uproject`.
2. Enforce `OEFVersion::IsCompatible` in `UOEFSessionSubsystem` and `AOEFGameModeBase::PreLogin`.
3. Compile and test `Win64`, `Linux`, and `Mac` builds on their respective workstations.

## 9. Required Files and Classes
- `Config/Windows/WindowsEngine.ini`, `Config/Linux/LinuxEngine.ini`, `Config/Mac/MacEngine.ini`, `OEFVersionInfo.h`

## 10. Unreal Engine Configuration
Verify `SF_VULKAN_SM5`/`SM6` on Linux and `SF_METAL_SM5`/`SM6` on macOS.

## 11. Dependencies
Windows 10/11 + VS2022, Linux + UE5 Clang, macOS + Xcode 15+.

## 12. Integration Requirements
`CP-01`–`CP-10` cross-platform matrix.

## 13. Testing Strategy
Execute `Docs/CrossPlatform/CROSS_PLATFORM_TESTING.md` across Windows, Linux, and macOS hosts/clients.

## 14. Acceptance Criteria
- Windows, Linux, and macOS players join the same LAN match; version mismatches rejected cleanly.

## 15. Potential Risks
OS firewall or multi-NIC UDP broadcast drops (mitigated by Manual IP fallback).

## 16. Common Failure Scenarios
Shader compilation errors on Metal or Vulkan from Windows-only material nodes.

## 17. Rollback Strategy
Revert platform `.ini` changes.

## 18. Documentation Updates
`Docs/CrossPlatform/*`, `Docs/Checklists/CROSS_PLATFORM_CHECKLIST.md`.

## 19. Deliverables
Cross-platform configs & version system (`IN_PROGRESS` — builds pending).

## 20. Definition of Done
All 3 OS builds compiled and `CP-01`–`CP-10` passed.
