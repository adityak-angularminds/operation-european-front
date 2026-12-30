# Steam Deck Compatibility Guide

## 1. Target Compatibility
Steam Deck runs **SteamOS (Arch Linux-based)** and supports either:
1. Native **Linux (`Win64` not needed)** shipping build with Vulkan (`SF_VULKAN_SM5`).
2. **Windows (`Win64`)** shipping build running under **Proton**.

## 2. Controller & Input Support
- `AOEFPlayerController` exposes `GamepadLookSensitivity` alongside `LookSensitivity` (`OEFPlayerController.h`) for right-stick aiming.
- All gameplay actions (`Move`, `Look`, `Jump`, `Sprint`, `Walk`, `Crouch`, `Aim`, `Fire`, `Reload`, `SwitchWeapon`, `SwitchShoulder`) use UE5 Enhanced Input, allowing Steam Input and native gamepad mappings to coexist.

## 3. UI Scaling & Performance Considerations
- **Resolution:** Target `1280×800` (16:10) native Steam Deck display with UMG DPI Scaling Curve configured for 720p/800p readability.
- **Graphics Preset:** Use **Low** or **Medium** scalability preset (`Config/DefaultScalability.ini`), disabling expensive Lumen reflections on handheld if targeting 60 FPS.
- **Network:** Steam Deck Wi-Fi supports LAN UDP discovery (`14001`) and gameplay (`7777`) on private routers without internet access.
