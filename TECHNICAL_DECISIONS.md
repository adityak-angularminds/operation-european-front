# Technical Decisions Log (ADR)

| ID | Decision | Rationale | Status |
| :--- | :--- | :--- | :--- |
| **ADR-001** | Use `OnlineSubsystemNull` + `IpNetDriver` for LAN | Zero-internet requirement; built-in UE5 LAN broadcast + direct IPv4 travel | Accepted |
| **ADR-002** | Separate `UOEFCharacterMovementComponent` with `FSavedMove_OEF` | Lag-free client-predicted sprinting, tactical walking, and aiming in multiplayer | Accepted |
| **ADR-003** | Extract `AOEFMatchGameModeBase` for all 4 GameModes | Eliminates duplicated match timer, respawn queue, and enemy-aware spawn logic | Accepted |
| **ADR-004** | Enforce `OEFVersionInfo.h` (`ProtocolVersion`, `ContentVersion`) | Prevents incompatible Windows/Linux/macOS clients from joining mismatched servers | Accepted |
| **ADR-005** | Isolate RHI settings in `Config/{Windows,Linux,Mac}` | Keeps gameplay C++ 100% platform-independent while supporting DX12, Vulkan, Metal | Accepted |
| **ADR-006** | Use `IPlatformInputDeviceMapper` + `PlayDynamicForceFeedback` | Cross-platform controller connect/disconnect & rumble without assuming DualSense haptics | Accepted |
