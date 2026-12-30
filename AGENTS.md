# AGENTS.md — Master AI Agent Instructions

> **Project:** Operation: European Front  
> **Governance:** Must be read alongside [Docs/MASTER_PROJECT_RULES.md](Docs/MASTER_PROJECT_RULES.md) (highest-level project rules).  
> **Engine:** Unreal Engine 5.4 (C++ & Blueprints)  
> **Platforms:** Windows 10/11 (`Win64`), Linux (`Linux`), macOS (`Mac`), Steam Deck (SteamOS)  
> **Multiplayer:** 2–16 Player LAN (Zero-Internet) + Optional Future Online Extension  

---

## 1. Project Overview
**Operation: European Front** is an original WWII-inspired third-person LAN multiplayer shooter. It features two fictionalized factions (**Allied Forces** and **Axis Forces**), four game modes (**Team Deathmatch**, **Free For All**, **Capture The Flag**, **Objective Control**), four original maps (**European Village**, **Forest Battlefield**, **Destroyed City**, **Military Base**), and universal keyboard/mouse + PlayStation/Xbox/generic gamepad support.

## 2. Project Goals
- Deliver a stable, server-authoritative 2–16 player LAN multiplayer experience across Windows, Linux, and macOS with zero internet requirement.
- Maintain a clean, modular C++ core with Blueprint presentation so any AI agent or developer can extend weapons, maps, modes, and UI safely.
- Never fabricate builds, asset creation, or test results.

## 3. Technology Stack
- **Engine:** Unreal Engine 5.4 (`OperationEuropeanFront.uproject`)
- **Languages:** C++20 (Unreal Build Tool V5), Unreal Blueprints (UMG, AnimBP)
- **Plugins:** `OnlineSubsystem`, `OnlineSubsystemNull`, `OnlineSubsystemUtils`, `EnhancedInput`
- **VCS:** Git (with Git LFS recommended for binary `.uasset` / `.umap` files)

## 4. Supported Platforms
- **Windows 10/11 (`Win64`):** DX12 (`PCD3D_SM6`) / DX11 (`PCD3D_SM5`) — `Config/Windows/WindowsEngine.ini`
- **Linux (`Linux`):** Vulkan (`SF_VULKAN_SM5` / `SF_VULKAN_SM6`) — `Config/Linux/LinuxEngine.ini`
- **macOS (`Mac`):** Metal (`SF_METAL_SM5` / `SF_METAL_SM6`) — `Config/Mac/MacEngine.ini`
- **Steam Deck:** Native Linux Vulkan or Win64 via Proton (`1280×800`, controller-first)

## 5. Game Architecture
- **Systems:** `UOEFGameInstance`, `UOEFInputSettingsSave`, `UOEFInputDeviceSubsystem`
- **Networking:** `UOEFSessionSubsystem` (`OnlineSubsystemNull` + Direct IP + `OEFVersion.h` / `OEFVersionInfo.h`)
- **GameModes & State:** `AOEFGameModeBase`, `AOEFMatchGameModeBase`, `AOEFLobbyGameMode`, `AOEFTeamDeathmatchGameMode`, `AOEFFreeForAllGameMode`, `AOEFCaptureTheFlagGameMode` (`AOEFFlagActor`), `AOEFObjectiveControlGameMode` (`AOEFObjectiveZone`), `AOEFGameStateBase`, `AOEFLobbyGameState`
- **Teams & Players:** `AOEFPlayerState`, `OEFTypes.h`
- **Characters & Components:** `AOEFCharacter`, `AOEFPlayerController`, `UOEFAnimInstance`, `UOEFCharacterMovementComponent`, `UOEFThirdPersonCameraComponent`, `UOEFHealthComponent`, `UOEFCombatComponent`
- **Weapons:** `AOEFWeaponBase`, `OEFWeaponTypes.h`

## 6. Coding Standards
- Keep functions small, single-purpose, and shallowly nested.
- Never duplicate logic across GameModes or UI; extract shared bases (`AOEFMatchGameModeBase`).
- Preserve existing comments and docstrings unless code changes require updates.

## 7. Unreal Engine C++ Standards
- Follow Epic C++ naming: `A` (Actor), `U` (UObject), `F` (Struct), `E` (Enum), `b` (bool), `OEF` project prefix.
- Use `TObjectPtr<>` for UObject member pointers.
- Disable `PrimaryActorTick.bCanEverTick` unless strictly required; use timers/delegates.
- Add concise docstrings to every new public class and method.

## 8. Blueprint Standards
- Blueprints (`BP_*`, `ABP_*`, `WBP_*`) handle visual presentation, UMG layout, animation graphs, and data defaults—not core networking or damage authority.
- Always inherit gameplay Blueprints from their corresponding C++ base (`AOEFCharacter`, `UOEFAnimInstance`, `AOEFWeaponBase`).

## 9. Multiplayer Networking Standards
- `OnlineSubsystemNull` handles zero-internet LAN hosting/discovery (UDP `14001`).
- `IpNetDriver` handles replication (UDP `7777`, 60 Hz LAN tick).
- Direct IPv4 travel (`JoinByIPAddress`) serves as a universal cross-platform fallback.

## 10. Cross-Platform Development Rules
- Never include OS-specific headers (`Windows.h`, etc.) in gameplay/networking C++ files.
- Keep RHI/platform settings isolated in `Config/Windows/`, `Config/Linux/`, and `Config/Mac/`.
- Enforce `OEFVersion::ProtocolVersion` and `OEFVersion::ContentVersion` on all joins.

## 11. Controller Compatibility Standards
- All gameplay & menu actions bind through Enhanced Input.
- Never assume DualSense haptics or legacy PS2/PS3 drivers exist natively on all OSes; fall back to `EOEFControllerBrand::UnknownGeneric` and `PlayDynamicForceFeedback`.

## 12. UI/UX Standards
- All 9 menus must support Mouse, Keyboard, and Gamepad D-Pad/Stick navigation with visible focus indicators.
- UI prompts must react to `UOEFInputDeviceSubsystem::OnActiveInputDeviceChanged`.

## 13. Asset Management Rules
- **100% Original or Properly Licensed Assets Only.** Never copy copyrighted game assets.
- Keep binary `.uasset`/`.umap` files inside `Content/` organized by domain (`Maps/`, `Characters/`, `Weapons/`, `UI/`, `Audio/`).

## 14. Documentation Requirements
- Update `DEVELOPMENT_STATUS.md`, `PHASE_TRACKER.md`, `CHANGELOG.md`, and relevant `Docs/` files whenever architecture, controls, or phase status changes.

## 15. Testing Requirements
- Never mark a test or phase `COMPLETED` without executing it on a compiled UE 5.4 build.
- Record actual results in `Docs/TESTING_PLAN.md`, `Docs/CrossPlatform/CROSS_PLATFORM_TESTING.md`, and `Docs/ControllerSupport/CONTROLLER_TESTING.md`.

## 16. Git and Version Control Rules
- Never overwrite existing files without inspecting them first.
- Commit logical, phase-scoped changes; keep `Binaries/`, `Intermediate/`, `Saved/` out of Git.

## 17. Security and Server Authority
- **Server Authority Always:** Hit detection, damage, ammo consumption, reload completion, team assignment, scoring, and match end are strictly server-authoritative (`HasAuthority()`).
- Host-only lobby actions (`ServerHostUpdateLobbySettings`, `ServerHostStartMatch`) must verify `IsHostController()`.

## 18. Performance Requirements
- Target 60+ FPS on Windows/Linux/macOS with **16 simultaneous players**.
- Avoid per-frame `Tick`; use `FTimerHandle` and event delegates.

## 19. Error Handling
- Bind `OnNetworkFailure` and `OnTravelFailure` (`UOEFSessionSubsystem`), validate IPv4/ports, enforce connection timeouts, and surface clear status messages via `OnConnectionStatusChanged`.

## 20. Agent Responsibilities
- Each specialized role is defined in `Docs/Agents/01_PROJECT_MANAGER_AGENT.md` through `12_DOCUMENTATION_AGENT.md`.

## 21. Development Workflow
- Follow `Docs/Agents/AGENT_WORKFLOW.md`: Inspect → Plan → Implement → Build/Test → Update Docs & Trackers.

## 22. Definition of Done
- Code compiles cleanly on target platforms without warnings/errors.
- Server authority and replication verified across multiple clients.
- Documentation, checklists, and tracking files updated with observed results.

## 23. Forbidden Practices
- **Never** fabricate build success, asset creation, or test results.
- **Never** bypass server authority for damage, score, or match state.
- **Never** copy copyrighted third-party game assets.
- **Never** introduce mandatory internet/cloud dependencies into LAN multiplayer.

## 24. Project Completion Requirements
- All 20 development phases verified, `Win64`/`Linux`/`Mac` packaged builds tested, 16-player LAN test matrix passed, and all checklists in `Docs/Checklists/` checked off.
