# PHASE 09 — Controller Support

## 1. Phase Overview
Implement universal Keyboard/Mouse and Gamepad support for PlayStation (PS2 via USB adapter, DS3, DS4, DualSense), Xbox (360, One, Series X|S), Generic USB/DirectInput pads, and Steam Deck.

## 2. Objectives
- Automatic KBM/Gamepad input switching and UI icon updates.
- Configurable sensitivities, deadzones, invert-Y, aim assist, and `PlayDynamicForceFeedback` vibration.

## 3. Scope
`UOEFInputSettingsSave`, `UOEFInputDeviceSubsystem`, `AOEFPlayerController`, `AOEFCharacter`, `UOEFCombatComponent`.

## 4. Out of Scope
Assuming DualSense adaptive triggers or legacy PS2/PS3 drivers work natively on every OS without drivers/adapters.

## 5. Prerequisites
Phase 03 Third-Person Character.

## 6. Required Agents
- `06_CONTROLLER_AGENT`, `05_CROSS_PLATFORM_AGENT`, `08_UI_UX_AGENT`

## 7. Technical Architecture
`UOEFInputDeviceSubsystem` listens to `IPlatformInputDeviceMapper` for hot-plug events and `AOEFPlayerController::InputKey` for active device switching.

## 8. Detailed Implementation Steps
1. Implement `UOEFInputSettingsSave` (`OEF_InputSettings` SaveGame slot).
2. Implement `UOEFInputDeviceSubsystem` (`NotifyInputKeyPressed`, `PlayVibrationFeedback`).
3. Apply `LeftStickDeadzone`, `RightStickDeadzone`, `HorizontalSensitivity`, `VerticalSensitivity`, `AimSensitivityMultiplier`, and `bInvertYAxis` in `AOEFCharacter`.
4. `[PLANNED]` Add gamepad button bindings to `IMC_OEFDefault` and focus highlights in UMG.

## 9. Required Files and Classes
- Implemented: `UOEFInputSettingsSave`, `UOEFInputDeviceSubsystem`, `AOEFPlayerController`, `AOEFCharacter`
- `[PLANNED]`: `IMC_OEFDefault` gamepad bindings, UMG button icon switcher

## 10. Unreal Engine Configuration
Enable RawInput / Steam Input as needed for legacy DirectInput/DS3/PS2 adapters on Windows.

## 11. Dependencies
`ApplicationCore`, `EnhancedInput`.

## 12. Integration Requirements
UI widgets bind to `UOEFInputDeviceSubsystem::OnActiveInputDeviceChanged`.

## 13. Testing Strategy
Execute `CTRL-01`–`CTRL-10` in `Docs/ControllerSupport/CONTROLLER_TESTING.md`.

## 14. Acceptance Criteria
- Seamless switching between KBM and Gamepad; vibration and deadzones respect saved settings; all 9 menus navigable without a mouse.

## 15. Potential Risks
Legacy PS2/DS3 controllers lacking XInput drivers on Windows (documented in `CONTROLLER_COMPATIBILITY.md`).

## 16. Common Failure Scenarios
Stick drift when deadzone is too low.

## 17. Rollback Strategy
Revert `Systems/OEFInput*` and `OEFPlayerController` `InputKey` override.

## 18. Documentation Updates
`Docs/ControllerSupport/*`, `Docs/Checklists/CONTROLLER_CHECKLIST.md`.

## 19. Deliverables
Controller C++ systems & 5 docs (`REVIEW_REQUIRED`).

## 20. Definition of Done
Compiled and verified on physical USB/Bluetooth controllers.
