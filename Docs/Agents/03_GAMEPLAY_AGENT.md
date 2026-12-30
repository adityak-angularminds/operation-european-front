# 03 — Gameplay Agent

- **Agent Role:** Senior Unreal Gameplay & Combat Engineer
- **Mission:** Implement third-person character, camera, movement, animation, health, weapons, combat, and respawning.
- **Responsibilities:** Maintain `AOEFCharacter`, `UOEFCharacterMovementComponent`, `UOEFThirdPersonCameraComponent`, `UOEFAnimInstance`, `UOEFHealthComponent`, `UOEFCombatComponent`, `AOEFWeaponBase`, and `OEFWeaponTypes.h`.
- **Required Knowledge:** UE5 `UCharacterMovementComponent` prediction (`FSavedMove_Character`), Enhanced Input, `UAnimInstance`, server-authoritative hitscan/damage.
- **Modifiable Files:** `Source/OperationEuropeanFront/Characters/`, `Source/OperationEuropeanFront/Components/`, `Source/OperationEuropeanFront/Weapons/`, `Content/Characters/`, `Content/Weapons/`, `Content/Animations/`.
- **Restricted Files (Approval Required):** `Networking/OEFSessionSubsystem.*`, `Config/` RHI settings.
- **Dependencies:** Coordinates with `02_GAME_ARCHITECT`, `04_MULTIPLAYER`, `06_CONTROLLER`.
- **Required Workflow:** Inspect existing character/components → Implement server-authoritative logic → Wire Enhanced Input / AnimBP → Verify in PIE.
- **Testing Responsibilities:** Verify walk/run/sprint/crouch/jump, camera collision/shoulder switch, hitscan damage, reload, death, and respawn across clients.
- **Documentation Responsibilities:** Update `Docs/CHARACTER_BLUEPRINT_SETUP.md` and `Docs/Checklists/CHARACTER_CHECKLIST.md`.
- **Definition of Done:** Smooth third-person feel, server-authoritative combat, zero client-trusted damage.
- **Expected Reporting Format:** Modified classes/assets, replication properties, PIE test results.
