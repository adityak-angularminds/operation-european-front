# Controller Troubleshooting

## 1. Controller Not Detected on Windows
- **Xbox 360/One/Series:** Verify it appears in `joy.cpl` (*Set up USB game controllers*).
- **DualShock 3 / PS2 USB Adapter:** Install **DsHidMini** (for DS3) or ensure the PS2 adapter is switched to **XInput** mode, or launch via Steam Input.
- **DualShock 4 / DualSense:** Enable Unreal Engine's **RawInput** plugin or **Steam Input** if using Bluetooth without 3rd-party drivers.

## 2. Stick Drift
- Increase **Left Stick Deadzone** or **Right Stick Deadzone** (`0.15` → `0.25`) in **Settings → Controller**.

## 3. Vibration Not Working
- Verify **Controller Enabled** and **Vibration Enabled** are checked in **Settings → Controller**, and that active input mode is `Gamepad` (not `KeyboardMouseOnly`).
- Legacy PS2/DirectInput adapters without XInput rumble drivers do not support `PlayDynamicForceFeedback`.
