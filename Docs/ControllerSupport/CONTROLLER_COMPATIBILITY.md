# Controller Compatibility

## 1. Supported Controller Matrix & OS Notes
All gameplay and menu navigation use **Unreal Engine Enhanced Input** (`UOEFInputDeviceSubsystem` + `UOEFInputSettingsSave`). **No legacy controller is assumed to work natively on every OS without drivers/adapters.**

| Controller | Windows 10/11 | Linux (Ubuntu) | macOS | Notes & Required Drivers / Adapters |
| :--- | :--- | :--- | :--- | :--- |
| **Xbox 360** | Native (XInput) | Native (`xpad`) | Requires 3rd-party driver or Steam Input | Wired USB or official Xbox 360 Wireless Receiver |
| **Xbox One / Series X\|S** | Native (XInput / BT) | Native (`xpad` / `xpadneo` BT) | Native (macOS 11+ USB/BT) | USB-C/Micro-USB or Bluetooth |
| **PlayStation 5 DualSense** | USB/BT (Steam Input or RawInput/DSX for full haptics) | Native (`hid_playstation` kernel 5.12+) | Native (macOS 11.3+) | Basic rumble via `PlayDynamicForceFeedback`; adaptive triggers not assumed |
| **PlayStation 4 DualShock 4** | USB/BT (Steam Input / DS4Windows / RawInput) | Native (`hid_sony`) | Native (macOS 10.15+) | Standard rumble supported |
| **PlayStation 3 DualShock 3** | Requires **DsHidMini** / Shibari / Steam Input | Native (`hid_sony`) | Limited (legacy pairing) | Not plug-and-play on Windows without driver |
| **PlayStation 2 (DualShock 2)** | Requires **PS2-to-USB Adapter** (XInput or DirectInput mode) | Requires USB Adapter (`hid` / `xboxdrv`) | Limited (adapter-dependent) | Treated as `UnknownGeneric` button icons |
| **Generic USB / DirectInput** | DirectInput / RawInput plugin or Steam Input | Native (`evdev` / SDL2) | HID-compliant pads | Falls back to `EOEFControllerBrand::UnknownGeneric` |
| **Steam Deck** | N/A | Native SteamOS | N/A | `EOEFControllerBrand::SteamDeck` / Standard Gamepad |
