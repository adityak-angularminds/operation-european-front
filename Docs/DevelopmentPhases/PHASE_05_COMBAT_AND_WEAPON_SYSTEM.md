# PHASE 05 — Combat and Weapon System

## 1. Phase Overview
Implement server-authoritative health, modular fictionalized WWII weapons, ammunition, reloading, hitscan combat, death, and respawning.

## 2. Objectives
- Separate weapon configuration (`FOEFWeaponConfig`) from `AOEFWeaponBase`.
- Enforce server-side hit detection, fire-rate checks, friendly-fire rules, and health/death replication.

## 3. Scope
`UOEFHealthComponent`, `UOEFCombatComponent`, `AOEFWeaponBase`, `OEFWeaponTypes.h`, and `[PLANNED]` weapon Blueprints (`BP_Weapon_Rifle`, `BP_Weapon_SMG`, `BP_Weapon_LMG`, `BP_Weapon_Sidearm`).

## 4. Out of Scope
Client-trusted damage (strictly forbidden).

## 5. Prerequisites
Phase 03 Third-Person Character.

## 6. Required Agents
- `03_GAMEPLAY_AGENT`, `04_MULTIPLAYER_AGENT`

## 7. Technical Architecture
```mermaid
sequenceDiagram
    participant Client
    participant Server as Server (UOEFCombatComponent)
    participant Health as Target UOEFHealthComponent
    Client->>Server: ServerFire(TraceStart, ShootDir)
    Server->>Server: Validate CanFire(), FireRate, ConsumeAmmo()
    Server->>Server: LineTraceSingleByChannel(ECC_Visibility)
    Server->>Health: ApplyPointDamage() -> OnTakeAnyDamage
    Health-->>Client: Replicate CurrentHealth / bIsDead
```

## 8. Detailed Implementation Steps
1. Implement `UOEFHealthComponent` (`CurrentHealth`, `MaxHealth`, `bIsDead`, `OnDeath`).
2. Implement `AOEFWeaponBase` and `FOEFWeaponConfig`.
3. Implement `UOEFCombatComponent` (`ServerFire`, `ServerReload`, `ServerSwitchWeapon`).
4. `[PLANNED]` Create 4 weapon Blueprints inheriting `AOEFWeaponBase` and assign to `DefaultWeaponClasses`.

## 9. Required Files and Classes
- Implemented: `UOEFHealthComponent`, `UOEFCombatComponent`, `AOEFWeaponBase`, `OEFWeaponTypes.h`
- `[PLANNED]`: `Content/Weapons/BP_Weapon_*`

## 10. Unreal Engine Configuration
Ensure `hand_r_weapon` socket exists on the character skeleton.

## 11. Dependencies
`AOEFCharacter`, `AOEFPlayerState`, `AOEFMatchGameModeBase`.

## 12. Integration Requirements
`AOEFCharacter::HandleCharacterDeath` notifies `AOEFMatchGameModeBase::NotifyPlayerKilled`.

## 13. Testing Strategy
2-player PIE test: verify friendly fire blocked, headshots apply `HeadshotMultiplier`, reload interrupts on weapon switch, and respawn restores full health.

## 14. Acceptance Criteria
- All damage, ammo, and death decisions executed exclusively on the server.

## 15. Potential Risks
Unvalidated `ServerFire` RPCs allowing rapid-fire exploits (mitigated by `LastFireTimeSeconds` check).

## 16. Common Failure Scenarios
Missing weapon socket causing weapon to spawn at character origin.

## 17. Rollback Strategy
Revert `Weapons/` and `Components/OEFCombatComponent.*` / `OEFHealthComponent.*`.

## 18. Documentation Updates
`Docs/TECHNICAL_ARCHITECTURE.md`, `Docs/ASSET_CATALOG.md`.

## 19. Deliverables
Combat, Health, and Weapon C++ systems (`REVIEW_REQUIRED`) + `[PLANNED]` weapon BPs.

## 20. Definition of Done
Compiled and verified in multi-client PIE combat.
