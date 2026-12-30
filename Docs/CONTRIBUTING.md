# Contributing Guide

## 1. Coding Standards (Unreal Engine C++)
- Follow Epic Games C++ Coding Standard (`PascalCase` for types/functions, `b` prefix for booleans, `EOEF` / `FOEF` / `UOEF` / `AOEF` prefixes for project types).
- Use `TObjectPtr<>` for UObject member pointers in headers.
- Disable `PrimaryActorTick.bCanEverTick` unless per-frame ticking is strictly necessary.
- Keep networking logic in `Networking/` and `GameModes/`, separate from `UI/`.
- Document every new public class and method with concise docstrings.

## 2. Project Structure
- `Source/OperationEuropeanFront/` — Modular C++ subfolders (`Characters/`, `Components/`, `Networking/`, `GameModes/`, `Teams/`, `Weapons/`, `UI/`, `Systems/`).
- `Config/` — `.ini` configuration files.
- `Content/` — Unreal `.uasset` and `.umap` files (created in Unreal Editor).
- `Docs/` — All architecture, design, setup, and QA documentation.

## 3. Workflow
1. Update `Docs/` whenever architecture, controls, or network settings change.
2. Never mark a feature or test as complete without compiling and verifying in Unreal Engine.
3. Log all bugs in `Docs/BUG_TRACKER.md` and test results in `Docs/TESTING_PLAN.md`.
