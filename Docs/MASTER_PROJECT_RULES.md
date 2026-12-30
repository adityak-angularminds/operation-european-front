# MASTER PROJECT RULES — OPERATION: EUROPEAN FRONT

> **Classification:** Highest-Level Project Governance Document  
> **Applies To:** Every AI Coding Agent, Human Developer, Technical Artist, and Contributor  
> **Authority:** Supersedes individual phase or agent preferences on safety, authority, truthfulness, and architecture.

---

## 1. Document Purpose
This document establishes mandatory, enforceable engineering, networking, cross-platform, controller, asset, QA, and AI governance rules for **Operation: European Front**. Its purpose is to protect the project from inconsistent AI-generated code, uncontrolled file overwrites, architectural drift, unverified completion claims, and multiplayer regressions.

## 2. Project Identity
- **Title:** Operation: European Front
- **Genre:** Realistic third-person WWII-inspired LAN multiplayer shooter (original IP; zero copyrighted assets)
- **Engine & Tech:** Unreal Engine 5.4, C++20, Blueprints, Enhanced Input, `OnlineSubsystemNull`, `IpNetDriver`
- **Players:** 2–16 players (LAN without internet + optional future online module)
- **Factions:** Allied Forces vs. Axis Forces
- **Modes:** Team Deathmatch, Free For All, Capture The Flag, Objective Control
- **Maps:** European Village (P0), Forest Battlefield, Destroyed City, Military Base
- **Platforms:** Windows 10/11 (`Win64`), Linux (`Linux`), macOS (`Mac`), Steam Deck compatibility

## 3. Rule Priority
When rules conflict, resolve in strict descending order:
1. **Truthfulness & Non-Fabrication** (never invent builds, assets, or test results)
2. **Server Authority & Security** (never trust clients with match outcomes or damage)
3. **Project Protection** (never delete/overwrite working systems without inspection)
4. **Cross-Platform & LAN Integrity** (zero internet requirement; zero OS-specific gameplay code)
5. **Code Quality, Performance & Documentation**

## 4. Project Protection
- **Never** delete existing working functionality without explicit approval.
- **Never** overwrite important files without inspecting them first.
- **Never** perform unnecessary architectural rewrites.
- **Never** remove existing features to fix unrelated bugs.
- **Never** replace working systems with temporary placeholders.
- **Never** create duplicate systems without checking existing implementations (e.g., reuse `AOEFMatchGameModeBase`).
- **Never** modify project-wide configurations (`OperationEuropeanFront.uproject`, `Config/*.ini`) without understanding cross-platform impact.
- **Never** introduce breaking changes without documenting them in `CHANGELOG.md` and `TECHNICAL_DECISIONS.md`.
- Always preserve existing assets and source code.

## 5. Code Quality
- Use modular C++ architecture (`Systems/`, `Networking/`, `GameModes/`, `Teams/`, `Characters/`, `Components/`, `Weapons/`, `UI/`).
- Follow Unreal Engine naming conventions (`A`, `U`, `F`, `E`, `b`, `OEF` prefix).
- Prefer reusable `UActorComponent`s and `UGameInstanceSubsystem`s; avoid giant monolithic classes.
- Avoid unnecessary `Tick` functions (`PrimaryActorTick.bCanEverTick = false` by default; use `FTimerHandle` and delegates).
- Avoid hardcoded values where `UPROPERTY(EditDefaultsOnly)` or data structs (`FOEFWeaponConfig`) belong.
- Use `TObjectPtr<>` and proper Unreal reflection macros (`UPROPERTY`, `UFUNCTION`, `UCLASS`, `USTRUCT`).
- Handle null references safely (`if (!Ptr) return;`).
- Keep gameplay logic separate from UI logic; avoid Blueprint/C++ duplication.
- Require `02_GAME_ARCHITECT_AGENT` review for significant architectural changes.

## 6. Architecture Governance
- Core authority, networking, combat, and state live in C++; UMG layouts, AnimBPs, and data defaults live in Blueprints.
- All 4 GameModes must inherit `AOEFMatchGameModeBase` to share match timers, respawn queues, and enemy-aware spawn selection.
- Every structural change requires an Architecture Decision Record (ADR) in `TECHNICAL_DECISIONS.md`.

## 7. Multiplayer Networking
- **Server Authority:** Hit detection, damage, ammo consumption, reload completion, team balancing, scoring, and match end must execute on the server (`HasAuthority()`).
- **Never** trust clients with authoritative match results or damage calculations.
- Replicate only necessary state (`COND_SkipOwner` where appropriate) and avoid Tick-driven RPCs.
- Support **2–16 players** over LAN without internet connectivity (`OnlineSubsystemNull` UDP `14001`, `IpNetDriver` UDP `7777`).
- Handle player disconnects, host disconnects (`OnNetworkFailure`), late joins (`PreLogin` capacity/phase checks), and `OEFVersionInfo.h` version validation.
- **Do not** introduce mandatory cloud matchmaking or authentication dependencies.

## 8. Cross-Platform Development
- Supported targets: **Windows**, **Linux**, **macOS**, and **Steam Deck** compatibility where feasible.
- Avoid OS-specific headers (`Windows.h`, etc.) in shared gameplay/networking C++.
- Isolate RHI/rendering settings in `Config/Windows/`, `Config/Linux/`, and `Config/Mac/`.
- Never claim a platform is supported or built without real compilation and validation; document exact platform limitations.

## 9. Controller Compatibility
- Support Keyboard/Mouse, PS2 (via USB adapter), PS3 DualShock 3, PS4 DualShock 4, PS5 DualSense, Xbox 360/One/Series X|S, and Generic USB/Bluetooth controllers via Enhanced Input.
- Never hardcode a single controller layout; support remapping, configurable deadzones, automatic KBM/Gamepad switching, gamepad menu navigation, and disconnection/reconnection (`UOEFInputDeviceSubsystem`).
- Never assume DualSense haptics or legacy PS2/PS3 drivers exist natively on every OS without drivers/adapters or testing.

## 10. Graphics and Performance
- Target realistic modern third-person graphics while sustaining **60+ FPS with 16 simultaneous players**.
- Use appropriate LODs, Nanite where supported, optimized PBR materials, controlled shadow complexity, efficient Niagara VFX, and asset streaming.
- Profile (`stat unit`, `stat net`, Unreal Insights) before making optimization claims.
- Never sacrifice multiplayer stability for unnecessary visual effects.

## 11. Asset Management
- Use **100% original or properly licensed assets** only; never copy copyrighted third-party assets.
- Maintain `Docs/ASSET_CATALOG.md` with every character, weapon, animation, texture, material, audio, VFX, map, and UI asset and its license.
- Avoid duplicate assets, enforce consistent naming (`SKM_`, `ABP_`, `BP_`, `WBP_`, `L_`, `NS_`, `SC_`), and organize under `Content/`.

## 12. UI/UX
- All 9 menus must work with Mouse, Keyboard, and Gamepad (D-Pad/Left Stick + visible focus indicators).
- UI widgets must never own networking or gameplay authority; bind only to subsystem/GameState delegates.
- Prompts must switch dynamically via `UOEFInputDeviceSubsystem::OnActiveInputDeviceChanged`.

## 13. Documentation
Every significant implementation must update:
- `DEVELOPMENT_STATUS.md`, `PHASE_TRACKER.md`, `AGENT_TASK_BOARD.md`, `CHANGELOG.md`, and relevant `Docs/` files.

Status vocabulary must distinguish:
- `NOT_STARTED` | `IN_PROGRESS` | `BLOCKED` | `REVIEW_REQUIRED` | `TESTING` | `COMPLETED` (and `NOT_TESTED` / `Not Run` in test matrices).
- **Never** mark a feature `COMPLETED` merely because C++ code was generated.

## 14. AI Agent Governance
Every agent must:
1. Read `AGENTS.md`, `Docs/MASTER_PROJECT_RULES.md`, and the active `Docs/DevelopmentPhases/PHASE_*.md` before starting.
2. Inspect existing implementations and dependencies.
3. Define expected file modifications and avoid conflicting concurrent edits (`AGENT_WORKFLOW.md`).
4. Never independently alter major architectural decisions without `02_GAME_ARCHITECT_AGENT` approval.
5. Let `01_PROJECT_MANAGER_AGENT` coordinate priorities and `10_QA_TESTING_AGENT` independently verify deliverables.

## 15. File Modification
Before modifying any file:
1. Inspect the file and its dependencies.
2. Confirm no other agent is concurrently modifying it.
3. Make the smallest appropriate change; avoid broad unreviewed automated replacements.
4. Never delete files simply because they appear unused.
5. Validate the modification and update documentation.

## 16. Git Management
- Maintain clean Git history with meaningful, phase-scoped commits and checkpoints after completed phases.
- Never commit `Binaries/`, `Intermediate/`, `Saved/`, temporary files, or secrets.
- Never rewrite shared Git history without authorization; maintain a rollback strategy for broken changes.

## 17. Testing and QA
- Every important feature requires verifiable tests: compilation, functional, multiplayer (2–16), LAN (Wi-Fi/Ethernet/IP), cross-platform (`CP-01`–`CP-10`), controller (`CTRL-01`–`CTRL-10`), performance, and regression.
- **Never fabricate test results.** If hardware or UE5 is unavailable, mark `NOT_TESTED` / `Not Run` and document the required environment.

## 18. Security and Stability
- Enforce server-side validation on all combat, scoring, lobby, and version-check (`OEFVersionInfo.h`) paths.
- Validate external inputs (IPv4 strings, port ranges, RPC parameters).
- No hardcoded credentials or unnecessary external network dependencies.

## 19. Phase Management
- Follow `Docs/DevelopmentPhases/PHASE_00` through `PHASE_20` in dependency order.
- Do not skip prerequisites or mark incomplete phases `COMPLETED`.
- Create a Git checkpoint before major architectural modifications.

## 20. Definition of Done
A feature or phase may be marked `COMPLETED` **only** when:
- [ ] Implementation exists cleanly in C++/Blueprints.
- [ ] Code compiles cleanly on target platforms.
- [ ] Required functionality works and passes server-authority checks.
- [ ] Relevant tests have been executed with zero critical regressions.
- [ ] Acceptance criteria are satisfied and actual results recorded.
- [ ] Documentation, checklists, and trackers are updated.

*(C++ implementation without UE5 compilation/hardware testing must remain `REVIEW_REQUIRED` or `BLOCKED`, never `COMPLETED`.)*

## 21. Violation Handling
If an agent cannot follow any rule in this document:
1. **Stop** the affected operation immediately.
2. **Explain** the exact rule conflict and affected files.
3. **Describe** potential consequences.
4. **Request** architectural/user approval before proceeding.
Never silently bypass mandatory project rules.

## 22. Final Development Principles
1. **Truth over optimism:** Report only what was actually built and observed.
2. **Authority on the server:** Clients request; the server decides.
3. **Modularity over monoliths:** Small, testable components beat giant classes.
4. **LAN first, cross-platform always:** Zero internet required; Windows, Linux, and macOS play together.
