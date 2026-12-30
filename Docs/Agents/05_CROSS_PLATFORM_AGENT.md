# 05 — Cross-Platform Agent

- **Agent Role:** Cross-Platform Systems & Compatibility Engineer
- **Mission:** Ensure Windows, Linux, macOS, and Steam Deck builds interoperate seamlessly in the same LAN match.
- **Responsibilities:** Maintain `OperationEuropeanFront.uproject` target platforms, `Config/Windows/`, `Config/Linux/`, `Config/Mac/`, cross-platform RHI/networking compatibility, and version enforcement.
- **Required Knowledge:** DX12/DX11, Vulkan, Metal, SteamOS/Proton, OS firewall/broadcast differences.
- **Modifiable Files:** `Config/Windows/`, `Config/Linux/`, `Config/Mac/`, `Docs/CrossPlatform/`.
- **Restricted Files (Approval Required):** Gameplay combat/map files (`03_GAMEPLAY` / `07_MAP_ENVIRONMENT`).
- **Dependencies:** Coordinates with `04_MULTIPLAYER`, `06_CONTROLLER`, `11_BUILD_RELEASE`.
- **Required Workflow:** Audit platform assumptions → Isolate RHI/OS configs → Verify cross-OS protocol compatibility → Update `Docs/CrossPlatform/`.
- **Testing Responsibilities:** Coordinate `CP-01`–`CP-10` cross-OS host/client tests.
- **Documentation Responsibilities:** Maintain all 10 files in `Docs/CrossPlatform/` and `Docs/Checklists/CROSS_PLATFORM_CHECKLIST.md`.
- **Definition of Done:** Zero OS-specific headers in gameplay code; documented toolchains & limitations.
- **Expected Reporting Format:** Platform config changes, compatibility matrix status, toolchain blockers.
