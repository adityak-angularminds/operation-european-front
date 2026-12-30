# PHASE 03 — Third-Person Character

## 1. Phase Overview
Build the third-person-only soldier character with network-predicted locomotion (walk, run, sprint, crouch, jump) and modular shoulder camera.

## 2. Objectives
- Implement `UOEFCharacterMovementComponent` with `FSavedMove_OEF`.
- Implement `UOEFThirdPersonCameraComponent` (adjustable distance `180–420 cm`, shoulder switch, collision, ADS/sprint FOV).

## 3. Scope
`AOEFCharacter`, `UOEFCharacterMovementComponent`, `UOEFThirdPersonCameraComponent`, Enhanced Input bindings.

## 4. Out of Scope
First-person camera (explicitly prohibited), final character art.

## 5. Prerequisites
Phase 02 Core Architecture.

## 6. Required Agents
- `03_GAMEPLAY_AGENT`, `06_CONTROLLER_AGENT`

## 7. Technical Architecture
`AOEFCharacter` uses `SetDefaultSubobjectClass<UOEFCharacterMovementComponent>` and `UOEFThirdPersonCameraComponent` driving `USpringArmComponent` + `UCameraComponent`.

## 8. Detailed Implementation Steps
1. Implement `UOEFCharacterMovementComponent` (`WalkSpeed=220`, `RunSpeed=420`, `SprintSpeed=620`, `AimSpeed=260`, `MaxWalkSpeedCrouched=200`).
2. Implement `UOEFThirdPersonCameraComponent` with auto-disabling interpolation tick.
3. Bind `IA_Move`, `IA_Look`, `IA_Jump`, `IA_Sprint`, `IA_Walk`, `IA_Crouch`, `IA_Aim`, `IA_SwitchShoulder`, `IA_CameraZoom`.

## 9. Required Files and Classes
- `AOEFCharacter`, `UOEFCharacterMovementComponent`, `UOEFThirdPersonCameraComponent`

## 10. Unreal Engine Configuration
Create `IMC_OEFDefault` and `IA_*` assets per `Docs/CHARACTER_BLUEPRINT_SETUP.md`.

## 11. Dependencies
`EnhancedInput` plugin.

## 12. Integration Requirements
Provides movement/aim state to `UOEFAnimInstance` and camera viewpoint to `UOEFCombatComponent`.

## 13. Testing Strategy
PIE 2-player test verifying sprint/walk/crouch/jump replication without rubberbanding.

## 14. Acceptance Criteria
- Smooth camera collision, shoulder switching, and replicated locomotion states.

## 15. Potential Risks
Client-server speed mismatch if `FSavedMove_OEF` compressed flags are omitted.

## 16. Common Failure Scenarios
Input actions not assigned in `BP_OEFCharacter` Class Defaults.

## 17. Rollback Strategy
Revert `Characters/` and `Components/OEFCharacterMovementComponent.*`.

## 18. Documentation Updates
`Docs/CHARACTER_BLUEPRINT_SETUP.md`, `Docs/CONTROLS.md`, `Docs/Checklists/CHARACTER_CHECKLIST.md`.

## 19. Deliverables
C++ character, movement, and camera modules, Enhanced Input assets, base Blueprints, and automated UE 5.4 tests (`TESTING`).

### C++ Hardening & Second-Pass Review Fixes (2026-12-30)
- **`UOEFCharacterMovementComponent`:**
  - Set `CrouchedHalfHeight` to `60.0f` (was UE default `40.0f`, smaller than capsule radius `42.0f`).
  - Synced server-authoritative compressed movement flags (`bWantsToSprint`, `bWantsToWalk`, `bIsAiming`) back to `AOEFCharacter::SyncReplicatedMovementFlags(...)` inside `UpdateFromCompressedFlags()` when `HasAuthority()`.
- **`UOEFThirdPersonCameraComponent`:**
  - Moved vertical height (`StandingVerticalOffset`/`CrouchingVerticalOffset`) to `CameraBoom->TargetOffset.Z` (world-space, pitch-independent) and kept only horizontal shoulder offset on `CameraBoom->SocketOffset.Y`.
  - Clamped `DesiredArmLength` to `[MinArmLength, MaxArmLength]` during `InitializeCamera`.
  - Added `SetWalking(bool)` and `SetMoving(bool)` and gated `SprintFOV` on `bIsSprinting && !bIsCrouching && !bIsWalking && bIsMoving` (prevents widening FOV when idle, crouched, or holding Walk+Sprint).
  - Exposed pure getters `IsAiming()`, `IsCrouching()`, `IsSprinting()`, `IsWalking()`, and `IsMoving()`.
- **`AOEFCharacter` & `Config/DefaultInput.ini`:**
  - Added `OnRep_ReplicatedSprinting()` and `OnRep_ReplicatedWalking()` for simulated proxies and gated `IsSprinting()` on `bReplicatedSprinting && !bIsCrouched && !bReplicatedWalking`.
  - Removed legacy `ServerSetSprinting` / `ServerSetWalking` / `ServerSetAiming` RPCs so `FSavedMove_OEF` compressed flags are the sole prediction channel.
  - Separated KBM and Gamepad input actions (`IA_MoveGamepad`, `IA_LookGamepad`, `IA_AimGamepad`) so mouse/keyboard never receive stick deadzones or `MovementSensitivity`, gamepad look is framerate-independent (`GamepadLookTurnRateDegPerSec * DeltaSeconds`), and analog `L2/LT` honors `FOEFControllerSettings::TriggerDeadzone`. Tracked `bAimInputKBM`/`bAimInputGamepad` and `bMovingKBM`/`bMovingGamepad` for seamless device transitions.
  - Zeroed `DefaultInput.ini` stick `DeadZone` to `0.000000` so `FOEFControllerSettings` radial deadzones are the single source of truth (no double-deadzone).
  - Added `InputJumpStarted()` (uncrouches when crouched, ignores when dead), `IsDead()` input guards, death-time crouch/camera/movement resets, and gated ragdoll physics on `!IsRunningDedicatedServer() && MeshComp->GetPhysicsAsset()`.

### UE 5.4.0 Build, Assets & Automation Test Results (2026-12-30)
- **Editor Build:** `OperationEuropeanFrontEditor Linux Development` — **8/8 actions, 0 errors, 0 warnings** (`16.16s`).
- **Automation Tests (`OEF.Phase03`):** **4/4 Passed (`EXIT CODE: 0`)**:
  - `OEF.Phase03.Camera.DistanceShoulderAndFOV` — `Success` (includes `TargetOffset.Z`, `SocketOffset.Z == 0`, idle sprint, walk+sprint, and crouch+sprint FOV checks)
  - `OEF.Phase03.Character.SubobjectsAndThirdPersonOnly` — `Success` (includes separated gamepad `InputAction` properties and legacy RPC removal checks)
  - `OEF.Phase03.Movement.SavedMoveCompressedFlags` — `Success`
  - `OEF.Phase03.Movement.SpeedsAndCrouchHeight` — `Success`
- **Generated & Reload-Verified Assets (`.uasset`):**
  - `Content/Input/`: 12 `IA_*` actions (`IA_Move`, `IA_MoveGamepad`, `IA_Look`, `IA_LookGamepad`, `IA_Jump`, `IA_Sprint`, `IA_Walk`, `IA_Crouch`, `IA_Aim`, `IA_AimGamepad`, `IA_SwitchShoulder`, `IA_CameraZoom`) + `IMC_OEFDefault` (23 KBM + Gamepad mappings; `IA_CameraZoom` moved to `=`/`-` and `D-Pad Up/Down` to free `Mouse Wheel` for Phase 5 weapon switching).
  - `Content/Characters/`: `BP_OEFCharacter` (all 12 `IA_*` actions assigned, compiled), `BP_OEFPlayerController` (`DefaultMappingContext = IMC_OEFDefault`, compiled).
- **Remaining Before `COMPLETED`:**
  - In Unreal Editor, enable `Negate` (`bX=false, bY=true, bZ=false`) on `Mouse2D` (`IA_Look`) and `Gamepad_Right2D` (`IA_LookGamepad`) in `IMC_OEFDefault` (UE 5.4 Python blocks editing `EditInstanceOnly` `bX`/`bY`/`bZ` on `InputModifierNegate` templates).
  - Assign placeholder mesh / `ABP_OEFCharacter` (Phase 04) and execute interactive 2-player PIE locomotion replication test.

## 20. Definition of Done
Compiled, unit-tested (4/4 `OEF.Phase03`), Enhanced Input assets created, and wired to `BP_OEFCharacter` / `BP_OEFPlayerController`. Pending `Negate Y` editor tweak and 2-player PIE verification (`TESTING`).
