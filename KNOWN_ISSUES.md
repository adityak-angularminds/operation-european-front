# Known Issues

| ID | Category | Description | Status | Workaround / Resolution |
| :--- | :--- | :--- | :--- | :--- |
| **KI-001** | Build Environment | Unreal Engine 5.4, Visual Studio 2022, UE5 Linux Clang, and macOS/Xcode are not installed in the current Linux workspace | `BLOCKED` | Build on a workstation with UE 5.4 + target OS SDK (`Docs/CrossPlatform/PLATFORM_DEPENDENCIES.md`) |
| **KI-002** | Binary Assets | `.uasset` and `.umap` files cannot be generated without Unreal Editor | `NOT_STARTED` | Author in Unreal Editor following `Docs/CHARACTER_BLUEPRINT_SETUP.md` & `Docs/MAP_DESIGN_DOCUMENT.md` |
| **KI-003** | LAN Broadcast | Virtual adapters (Hyper-V, WSL, VPNs) may block UDP `14001` LAN discovery | `REVIEW_REQUIRED` | Use Manual IP Connection (`JoinByIPAddress`) or disable unused virtual adapters |
| **KI-004** | Host Migration | Seamless host migration is not implemented on Listen Servers | `REVIEW_REQUIRED` | Clients return cleanly to `L_MainMenu` via `OnNetworkFailure` |
