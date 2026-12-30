# Known Issues

| ID | Category | Description | Status | Workaround / Resolution |
| :--- | :--- | :--- | :--- | :--- |
| **KI-001** | Build Environment | Visual Studio 2022/WinSDK and macOS/Xcode are not installed on this Linux host (UE 5.4.0 Linux **is** installed at `/home/am-pc-16/Downloads/Linux_Unreal_Engine_5.4.0` with bundled `v22_clang-16.0.6`) | `IN_PROGRESS` | Build Linux locally; build Win64/Mac on target OS workstations (`Docs/CrossPlatform/PLATFORM_DEPENDENCIES.md`) |
| **KI-002** | Binary Assets | `.uasset` and `.umap` files cannot be generated without Unreal Editor | `NOT_STARTED` | Author in Unreal Editor following `Docs/CHARACTER_BLUEPRINT_SETUP.md` & `Docs/MAP_DESIGN_DOCUMENT.md` |
| **KI-003** | LAN Broadcast | Virtual adapters (Hyper-V, WSL, VPNs) may block UDP `14001` LAN discovery | `REVIEW_REQUIRED` | Use Manual IP Connection (`JoinByIPAddress`) or disable unused virtual adapters |
| **KI-004** | Host Migration | Seamless host migration is not implemented on Listen Servers | `REVIEW_REQUIRED` | Clients return cleanly to `L_MainMenu` via `OnNetworkFailure` |
| **KI-005** | Config | `Config/DefaultGame.ini` `ProjectID=4F654630-5757-324C-414E-4D554C544950` logs `LoadConfig: import failed for ProjectID` in UE 5.4.0 | `REVIEW_REQUIRED` | Regenerate/format `ProjectID` as a valid UE5 GUID (`Digits` format or via Project Settings) |
