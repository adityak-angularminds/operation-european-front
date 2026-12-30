# PHASE 04 — Animation System

## 1. Phase Overview
Create the C++ `UOEFAnimInstance` and Unreal Editor Animation Blueprint (`ABP_OEFCharacter`) supporting idle, walk, run, sprint, crouch, jump, weapon-holding, reload, hit reaction, and death animations.

## 2. Objectives
- Expose replicated locomotion and aim-offset variables from `UOEFAnimInstance`.
- Build `[PLANNED]` `ABP_OEFCharacter` state machines and BlendSpaces using UE5 Mannequin placeholder assets initially.

## 3. Scope
`UOEFAnimInstance` (implemented), `ABP_OEFCharacter` and `[PLANNED]` animation montages.

## 4. Out of Scope
Final custom mocap WWII animations (Phase 15+ polish).

## 5. Prerequisites
Phase 03 Third-Person Character.

## 6. Required Agents
- `03_GAMEPLAY_AGENT`

## 7. Technical Architecture
`UOEFAnimInstance::NativeUpdateAnimation` reads `AOEFCharacter` velocity, `GetBaseAimRotation()`, `bIsCrouched`, `IsSprinting()`, `IsWalkingTactical()`, and `IsAiming()`.

## 8. Detailed Implementation Steps
1. Verify `UOEFAnimInstance` compiles with `AnimGraphRuntime` (`UKismetAnimationLibrary::CalculateDirection`).
2. `[PLANNED]` In Unreal Editor, create `ABP_OEFCharacter` inheriting from `UOEFAnimInstance`.
3. `[PLANNED]` Wire 2D Locomotion BlendSpace, Crouch state, Jump/Fall loop, AimOffset (`AimPitch`, `AimYaw`), and UpperBody Montage slot for Reload/Fire/HitReact.

## 9. Required Files and Classes
- Implemented: `UOEFAnimInstance` (`Characters/OEFAnimInstance.h/.cpp`)
- `[PLANNED]`: `/Game/Animations/ABP_OEFCharacter`, `/Game/Characters/Placeholder/SKM_Quinn`

## 10. Unreal Engine Configuration
`AnimGraphRuntime` in `OperationEuropeanFront.Build.cs`.

## 11. Dependencies
`AOEFCharacter`, `UOEFCharacterMovementComponent`.

## 12. Integration Requirements
Animation Blueprint must react cleanly to `COND_SkipOwner` replicated states on simulated proxies.

## 13. Testing Strategy
Verify remote clients observe crouch, sprint, aim, and jump animations smoothly in 2-player PIE.

## 14. Acceptance Criteria
- No T-posing or foot-sliding; remote proxies animate accurately.

## 15. Potential Risks
Per-frame heavy traces in `NativeUpdateAnimation`.

## 16. Common Failure Scenarios
Forgetting to assign `ABP_OEFCharacter` in `BP_OEFCharacter` Mesh component.

## 17. Rollback Strategy
Revert `ABP_OEFCharacter` or `OEFAnimInstance.*`.

## 18. Documentation Updates
`Docs/CHARACTER_BLUEPRINT_SETUP.md`, `Docs/ASSET_CATALOG.md`.

## 19. Deliverables
`UOEFAnimInstance` C++ (`REVIEW_REQUIRED`) + `[PLANNED]` `ABP_OEFCharacter`.

## 20. Definition of Done
All locomotion, reload, and death states verified across local and remote players.
