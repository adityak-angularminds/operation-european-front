# Controller Support Checklist

- [x] `UOEFInputSettingsSave` local persistence for deadzones, sensitivities, invert-Y, vibration, layouts, aim assist
- [x] `UOEFInputDeviceSubsystem` (`IPlatformInputDeviceMapper` hot-plug + automatic KBM/Gamepad switching)
- [x] `PlayDynamicForceFeedback` vibration for weapon fire, reload, damage, explosion
- [x] Deadzones & horizontal/vertical/aim sensitivities applied in `AOEFCharacter`
- [ ] Gamepad bindings added to `IMC_OEFDefault` in Unreal Editor
- [ ] Dynamic KBM/PlayStation/Xbox/Generic button prompt icons wired in UMG
- [ ] All 9 menus navigable via D-Pad / Left Stick with visible focus highlights
- [ ] Physical controller matrix (`CTRL-01`–`CTRL-10`) executed
