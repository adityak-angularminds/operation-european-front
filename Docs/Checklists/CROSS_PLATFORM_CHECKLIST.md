# Cross-Platform Compatibility Checklist

- [x] `TargetPlatforms` includes `Windows`, `Linux`, `Mac`
- [x] Per-platform RHI configs isolated (`Config/Windows`, `Config/Linux`, `Config/Mac`)
- [x] Zero OS-specific headers in gameplay or networking C++ files
- [x] `OEFVersionInfo.h` enforces `ProtocolVersion` and `ContentVersion` across platforms
- [x] `FOEFSessionResult` exposes `HostPlatform` (`Windows`, `Linux`, `Mac`)
- [ ] `Win64` Shipping build compiled and verified
- [ ] `Linux` Shipping build compiled and verified
- [ ] `Mac` Shipping build compiled and verified
- [ ] Cross-OS LAN matrix (`CP-01`–`CP-10`) executed on real machines
