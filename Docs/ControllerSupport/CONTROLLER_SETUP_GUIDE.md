# Controller Setup Guide

## 1. Input Modes (`FOEFControllerSettings`)
Players can choose between three input modes in **Settings → Controls / Controller**:
1. **Automatic Switching (Default):** `UOEFInputDeviceSubsystem` monitors `AOEFPlayerController::InputKey` and automatically switches UI button prompts between Keyboard/Mouse and Gamepad based on the last active device.
2. **Keyboard & Mouse Only:** Locks UI prompts to Keyboard/Mouse.
3. **Game Controller Only:** Locks UI prompts to Gamepad.

## 2. Controller Settings & Local Persistence
All preferences are saved locally to `OEF_InputSettings.sav` via `UOEFInputSettingsSave`:
- **Controller Enabled / Disabled** (`bControllerEnabled`)
- **Vibration Enabled / Disabled** (`bVibrationEnabled`)
- **Horizontal & Vertical Camera Sensitivity** (`0.1–5.0`)
- **Movement Sensitivity** (`0.2–2.0`) & **Aim Sensitivity Multiplier** (`0.1–2.0`)
- **Invert Vertical Camera** (`bInvertYAxis`)
- **Stick & Trigger Deadzones** (`LeftStickDeadzone`, `RightStickDeadzone`, `TriggerDeadzone`)
- **Controller Layout** (`Default`, `Tactical`, `Lefty`)
- **Aim Assist** (`bAimAssistEnabled`, `AimAssistStrength` — configurable and balanced for multiplayer)

## 3. UI Gamepad Navigation
All menus (Main Menu, LAN Menu, Server Browser, Host Settings, Multiplayer Lobby, Team Selection, Pause Menu, Settings, Scoreboard) support D-Pad / Left Stick focus navigation, `A / Cross` Confirm, and `B / Circle` Back with visible focus highlight borders.
