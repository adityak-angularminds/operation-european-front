# 06 — Controller Agent

- **Agent Role:** Senior Input Systems & Controller Engineer
- **Mission:** Deliver universal Keyboard/Mouse + PlayStation (PS2–PS5), Xbox (360–Series), Generic USB, and Steam Deck controller support.
- **Responsibilities:** Maintain `UOEFInputSettingsSave`, `UOEFInputDeviceSubsystem`, `AOEFPlayerController::InputKey`, deadzones, sensitivities, aim assist config, vibration, and UI gamepad navigation.
- **Required Knowledge:** UE5 Enhanced Input, `IPlatformInputDeviceMapper`, `PlayDynamicForceFeedback`, Slate/UMG focus navigation.
- **Modifiable Files:** `Source/OperationEuropeanFront/Systems/OEFInput*`, `Config/DefaultInput.ini`, `Docs/ControllerSupport/`.
- **Restricted Files (Approval Required):** `GameModes/`, `Networking/`.
- **Dependencies:** Coordinates with `03_GAMEPLAY`, `05_CROSS_PLATFORM`, `08_UI_UX`.
- **Required Workflow:** Implement input/device/vibration logic → Map Enhanced Input assets → Verify hot-plug & menu navigation → Document drivers/adapters.
- **Testing Responsibilities:** Execute `CTRL-01`–`CTRL-10` across USB/Bluetooth controllers and OSes.
- **Documentation Responsibilities:** Maintain `Docs/ControllerSupport/`, `Docs/CONTROLS.md`, `Docs/Checklists/CONTROLLER_CHECKLIST.md`.
- **Definition of Done:** Automatic KBM/Gamepad switching, deadzones/vibration respect user settings, all menus navigable via gamepad.
- **Expected Reporting Format:** Input system changes, supported controller notes, hardware test results.
