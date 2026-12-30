# PHASE 15 — Audio and Visual Effects

## 1. Phase Overview
Implement original/licensed WWII-inspired audio (music, footsteps, weapon SFX, reloads, ambience, UI SFX, match/victory stingers) and Niagara VFX (muzzle flashes, impacts, smoke, explosions).

## 2. Objectives
- Create SoundClasses/SoundMixes for independent Master, Music, SFX, and UI volume control.
- Hook Niagara effects into `AOEFWeaponBase::BP_OnWeaponFired` and character animations.

## 3. Scope
`[PLANNED]` `/Game/Audio/` and `/Game/VFX/` assets + SoundMix settings integration.

## 4. Out of Scope
Copyrighted third-party audio or VFX assets.

## 5. Prerequisites
Phases 04, 05, 11.

## 6. Required Agents
- `09_AUDIO_VFX_AGENT`, `03_GAMEPLAY_AGENT`, `08_UI_UX_AGENT`

## 7. Technical Architecture
`AOEFWeaponBase::MulticastPlayFireEffects` invokes `BP_OnWeaponFired` on all clients for synchronized muzzle flash, tracer, impact, and 3D attenuated gunshot audio.

## 8. Detailed Implementation Steps
1. `[PLANNED]` Create `SC_Master`, `SC_Music`, `SC_SFX`, `SC_UI` SoundClasses and `SM_OEFMaster` SoundMix.
2. `[PLANNED]` Import/create original weapon, footstep, reload, ambience, and UI SFX.
3. `[PLANNED]` Create Niagara systems (`NS_MuzzleFlash`, `NS_BulletImpact_Concrete`, `NS_Smoke`, `NS_Explosion`).

## 9. Required Files and Classes
- `[PLANNED]`: `/Game/Audio/*`, `/Game/VFX/*`
- Existing hook: `AOEFWeaponBase::MulticastPlayFireEffects`

## 10. Unreal Engine Configuration
Configure audio concurrency limits for 16-player firefights.

## 11. Dependencies
Licensed/original audio & VFX assets.

## 12. Integration Requirements
Volume sliders in Settings Menu (`WBP_Settings`) must persist locally and adjust SoundMixes.

## 13. Testing Strategy
16-player combat stress test verifying zero audio clipping and GPU particle budget compliance.

## 14. Acceptance Criteria
- Independent volume controls work; audio/VFX replicate cleanly in multiplayer.

## 15. Potential Risks
Excessive Niagara overdraw from smoke/explosions on integrated GPUs or Steam Deck.

## 16. Common Failure Scenarios
Missing sound attenuation causing global gunshot volume.

## 17. Rollback Strategy
Disable/swap heavy Niagara emitters via Scalability quality levels.

## 18. Documentation Updates
`Docs/ASSET_CATALOG.md`.

## 19. Deliverables
Audio & VFX asset suite (`NOT_STARTED`).

## 20. Definition of Done
Verified in 16-player multiplayer with clean frame times and volume persistence.
