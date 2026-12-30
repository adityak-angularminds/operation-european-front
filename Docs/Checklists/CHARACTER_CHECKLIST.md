# Character & Combat Checklist

- [x] Third-person-only camera (`USpringArmComponent` + `UCameraComponent`) — no first-person mode
- [x] `UOEFThirdPersonCameraComponent` (adjustable distance, shoulder switch, collision, ADS/sprint FOV)
- [x] `UOEFCharacterMovementComponent` with `FSavedMove_OEF` prediction (Walk, Run, Sprint, Crouch, Jump)
- [x] `UOEFAnimInstance` exposing locomotion & aim-offset properties
- [x] `UOEFHealthComponent`, `UOEFCombatComponent`, `AOEFWeaponBase` server-authoritative combat
- [x] Enhanced Input assets (`IMC_OEFDefault`, 12 `IA_*` actions with separated KBM/Gamepad move, look & aim + conflict-free zoom) created, reload-verified, and wired to `BP_OEFCharacter` & `BP_OEFPlayerController`
- [x] Phase 03 UE 5.4 automation tests (`OEF.Phase03`: 4/4 passed)
- [ ] In Unreal Editor, add `Negate Y` (`bX=false, bY=true, bZ=false`) modifier to `Mouse2D` (`IA_Look`) & `Gamepad_Right2D` (`IA_LookGamepad`) in `IMC_OEFDefault`
- [ ] Placeholder `SKM_Quinn` / `ABP_OEFCharacter` created and assigned in `BP_OEFCharacter`
- [ ] Movement, camera, firing, reloading, death, and respawn verified in 2-player PIE
