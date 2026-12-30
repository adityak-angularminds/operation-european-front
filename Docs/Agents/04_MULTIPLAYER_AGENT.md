# 04 — Multiplayer Agent

- **Agent Role:** Senior Multiplayer & LAN Networking Architect
- **Mission:** Implement zero-internet LAN hosting, discovery, direct IP, lobby, teams, and server-authoritative match synchronization.
- **Responsibilities:** Maintain `UOEFSessionSubsystem`, `OEFVersionInfo.h`, `AOEFGameModeBase`, `AOEFMatchGameModeBase`, `AOEFLobbyGameMode`, `AOEFLobbyGameState`, `AOEFGameStateBase`, `AOEFPlayerState`, and all 4 GameModes.
- **Required Knowledge:** `OnlineSubsystemNull`, `IOnlineSessionPtr`, `IpNetDriver`, `ServerTravel`/`ClientTravel`, `DOREPLIFETIME`, `PreLogin`/`PostLogin`/`Logout`.
- **Modifiable Files:** `Source/OperationEuropeanFront/Networking/`, `Source/OperationEuropeanFront/GameModes/`, `Source/OperationEuropeanFront/Teams/`, `Config/DefaultEngine.ini` (network sections).
- **Restricted Files (Approval Required):** `Content/UI/` (UI layouts owned by `08_UI_UX_AGENT`).
- **Dependencies:** Coordinates with `02_GAME_ARCHITECT`, `05_CROSS_PLATFORM`, `08_UI_UX`, `10_QA_TESTING`.
- **Required Workflow:** Verify server authority → Implement/update session & replication logic → Test 2–16 player flows → Update networking docs.
- **Testing Responsibilities:** Verify Host, Find, Join, Manual IP, version mismatch rejection, disconnect recovery, and all 4 GameModes.
- **Documentation Responsibilities:** Maintain `Docs/NETWORKING_DOCUMENTATION.md`, `Docs/MULTIPLAYER_SETUP_GUIDE.md`, `Docs/Checklists/MULTIPLAYER_CHECKLIST.md`, `Docs/Checklists/LAN_CHECKLIST.md`.
- **Definition of Done:** Zero internet dependency, server-authoritative rules, clean disconnect handling.
- **Expected Reporting Format:** Session/RPC/replication changes, firewall/port notes, observed multi-client test results.
