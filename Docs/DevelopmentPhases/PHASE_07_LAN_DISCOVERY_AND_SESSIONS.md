# PHASE 07 — LAN Discovery and Sessions

## 1. Phase Overview
Implement zero-internet LAN session creation, UDP broadcast discovery, session joining, expiration, destruction, and manual IPv4 connection.

## 2. Objectives
- Wrap `OnlineSubsystemNull` (`IOnlineSessionPtr`) in `UOEFSessionSubsystem`.
- Provide IPv4 validation, configurable port, timeout timer, and status messages.

## 3. Scope
`UOEFSessionSubsystem`, `OEFVersionInfo.h`, `FOEFHostSettings`, `FOEFSessionResult`.

## 4. Out of Scope
Internet relay/NAT punchthrough.

## 5. Prerequisites
Phase 06 Multiplayer Networking.

## 6. Required Agents
- `04_MULTIPLAYER_AGENT`, `05_CROSS_PLATFORM_AGENT`

## 7. Technical Architecture
`OnlineSubsystemNull` uses UDP `14001` for `bIsLanQuery = true` discovery and UDP `7777` for `ClientTravel`.

## 8. Detailed Implementation Steps
1. Implement `HostLANSession` with async `bCreateSessionOnDestroy` guard.
2. Implement `FindLANSessions` with `HostPlatform`, `GameVersion`, `ProtocolVersion`, `ContentVersion`, and `GetActiveDiscoveredSessions()` expiration pruning.
3. Implement `JoinLANSessionByIndex` with version check and `JoinByIPAddress` with IPv4 validation + 15s timeout timer.

## 9. Required Files and Classes
- `UOEFSessionSubsystem` (`Networking/OEFSessionSubsystem.h/.cpp`), `OEFVersionInfo.h`, `OEFTypes.h`

## 10. Unreal Engine Configuration
`DefaultPlatformService=Null`, `[OnlineSubsystemNull] bEnabled=True`, `LANQueryTimeout=5.0`.

## 11. Dependencies
`OnlineSubsystem`, `OnlineSubsystemNull`, `OnlineSubsystemUtils`.

## 12. Integration Requirements
Exposes `OnConnectionStatusChanged`, `OnFindSessionsComplete`, `OnCreateSessionComplete` for UMG UI.

## 13. Testing Strategy
Execute `TEST 11`–`TEST 14` (Wi-Fi discovery, Ethernet discovery, Manual IP, Windows Firewall) on local machines.

## 14. Acceptance Criteria
- Zero internet required; hosts discoverable and joinable via browser or IPv4.

## 15. Potential Risks
Virtual adapters (Hyper-V/WSL/VPN) blocking UDP `14001` broadcast.

## 16. Common Failure Scenarios
Calling `CreateSession` before `DestroySession` completes (handled via `bCreateSessionOnDestroy`).

## 17. Rollback Strategy
Revert `OEFSessionSubsystem.*`.

## 18. Documentation Updates
`Docs/MULTIPLAYER_SETUP_GUIDE.md`, `Docs/CrossPlatform/CROSS_PLATFORM_NETWORKING.md`, `Docs/Checklists/LAN_CHECKLIST.md`.

## 19. Deliverables
LAN Session Subsystem (`REVIEW_REQUIRED`).

## 20. Definition of Done
Verified on multi-instance and physical LAN hardware.
