# Character & Combat Checklist

- [x] Third-person-only camera (`USpringArmComponent` + `UCameraComponent`) — no first-person mode
- [x] `UOEFThirdPersonCameraComponent` (adjustable distance, shoulder switch, collision, ADS/sprint FOV)
- [x] `UOEFCharacterMovementComponent` with `FSavedMove_OEF` prediction (Walk, Run, Sprint, Crouch, Jump)
- [x] `UOEFAnimInstance` exposing locomotion & aim-offset properties
- [x] `UOEFHealthComponent`, `UOEFCombatComponent`, `AOEFWeaponBase` server-authoritative combat
- [ ] Placeholder `SKM_Quinn` / `ABP_OEFCharacter` & `BP_OEFCharacter` created in Unreal Editor
- [ ] Enhanced Input assets (`IMC_OEFDefault`, `IA_*`) created and assigned
- [ ] Movement, camera, firing, reloading, death, and respawn verified in 2-player PIE
