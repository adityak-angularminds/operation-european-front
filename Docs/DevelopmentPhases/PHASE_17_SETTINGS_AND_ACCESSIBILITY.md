# PHASE 17 — Settings and Accessibility

## 1. Phase Overview
Implement the complete local Settings system covering Video, Audio, Controls, Controller, and Gameplay camera preferences.

## 2. Objectives
- Integrate `UGameUserSettings` (Resolution, Fullscreen/Windowed, V-Sync, FPS Limit, Low/Medium/High/Epic presets).
- Integrate Audio SoundMix sliders and `UOEFInputSettingsSave` controller/camera settings.

## 3. Scope
`[PLANNED]` Settings Manager / `WBP_Settings` + `UOEFInputSettingsSave` (implemented).

## 4. Out of Scope
Cloud profile syncing.

## 5. Prerequisites
Phases 09, 10, 15.

## 6. Required Agents
- `08_UI_UX_AGENT`, `06_CONTROLLER_AGENT`, `09_AUDIO_VFX_AGENT`

## 7. Technical Architecture
Video settings persist via UE5 `UGameUserSettings::ApplySettings(false)`; input/controller settings persist via `UOEFInputSettingsSave::SaveInputSettings`.

## 8. Detailed Implementation Steps
1. `[PLANNED]` Wire Video tab to `UGameUserSettings` and `Config/DefaultScalability.ini` presets.
2. `[PLANNED]` Wire Audio tab to `SM_OEFMaster` SoundMix overrides.
3. `[PLANNED]` Wire Controls/Controller/Gameplay tabs to `AOEFPlayerController::ApplyAndSaveControllerSettings` and `UOEFThirdPersonCameraComponent`.

## 9. Required Files and Classes
- Implemented: `UOEFInputSettingsSave`
- `[PLANNED]`: `WBP_Settings`, Audio settings SaveGame

## 10. Unreal Engine Configuration
`Config/DefaultScalability.ini` presets (`0..3`).

## 11. Dependencies
`UMG`, `UGameUserSettings`, `UOEFInputSettingsSave`.

## 12. Integration Requirements
Accessible from both Main Menu and Pause Menu.

## 13. Testing Strategy
Change every setting, restart game, verify persistence across Windows/Linux/macOS.

## 14. Acceptance Criteria
- All settings apply immediately and persist across restarts.

## 15. Potential Risks
Invalid resolution selection on secondary monitors or Steam Deck `1280×800`.

## 16. Common Failure Scenarios
Forgetting `SaveSettings()` after `ApplySettings()`.

## 17. Rollback Strategy
Reset `GameUserSettings.ini` and `OEF_InputSettings.sav`.

## 18. Documentation Updates
`Docs/UI_UX_DOCUMENT.md`, `Docs/ControllerSupport/CONTROLLER_SETUP_GUIDE.md`.

## 19. Deliverables
Persistent Settings UI & backend (`NOT_STARTED`).

## 20. Definition of Done
Verified across all presets and platforms.
