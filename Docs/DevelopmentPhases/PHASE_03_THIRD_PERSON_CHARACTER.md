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
C++ character, movement, and camera modules (`REVIEW_REQUIRED`).

## 20. Definition of Done
Compiled, wired to `BP_OEFCharacter`, and verified in 2-player PIE.
