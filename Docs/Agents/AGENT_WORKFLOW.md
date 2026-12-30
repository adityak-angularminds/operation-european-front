# AI Agent Workflow System

> **Note:** Antigravity may execute as a single coordinated agent or with subagents. These rules govern both single-agent sequential execution and multi-agent coordination.

## 1. Workflow Lifecycle

```mermaid
flowchart LR
    Receive["1. Receive Task"] --> Inspect["2. Inspect Existing Files & Trackers"]
    Inspect --> Lock["3. Check File Ownership & Dependencies"]
    Lock --> Implement["4. Implement Modular Changes"]
    Implement --> Verify["5. Compile & Test (No Fake Passes)"]
    Verify --> Docs["6. Update Docs, Checklists & Trackers"]
    Docs --> Report["7. Report Observed Results"]
```

## 2. Core Coordination Rules
1. **Inspect Before Writing:** Read `Docs/MASTER_PROJECT_RULES.md`, `AGENTS.md`, `DEVELOPMENT_STATUS.md`, `PHASE_TRACKER.md`, and target source files before editing.
2. **Prevent Conflicting Edits:** Multiple agents must **never** simultaneously edit shared critical files (`OEFCharacter.*`, `OEFPlayerController.*`, `OEFSessionSubsystem.*`, `OperationEuropeanFront.Build.cs`). The `01_PROJECT_MANAGER_AGENT` sequences integration.
3. **Architecture Changes:** Any new subsystem, replicated property, or module dependency requires `02_GAME_ARCHITECT_AGENT` review and an ADR entry in `TECHNICAL_DECISIONS.md`.
4. **Testing & Truthfulness:** Never mark a task `COMPLETED` or a test `Passed` unless compiled and verified in Unreal Engine 5.4.
5. **Documentation Sync:** Every code or config change must update `DEVELOPMENT_STATUS.md`, `CHANGELOG.md`, and relevant `Docs/` files.
