# Networking Documentation

## 1. LAN Architecture Overview
**Operation: European Front** uses Unreal Engine 5's **`OnlineSubsystemNull`** (`IOnlineSessionPtr`) for zero-internet LAN session hosting and discovery, paired with **`IpNetDriver`** for server-authoritative gameplay replication over UDP port `7777` (and LAN discovery beacon UDP port `14001`).

```mermaid
sequenceDiagram
    participant Host as Host (Listen Server)
    participant LAN as Local Subnet (UDP Broadcast)
    participant Client as Joining Client

    Host->>Host: UOEFSessionSubsystem::HostLANSession()
    Host->>LAN: Advertise Session (bIsLANMatch = true)
    Host->>Host: OpenLevel(/Game/Maps/L_Lobby?listen)
    Client->>LAN: UOEFSessionSubsystem::FindLANSessions()
    LAN-->>Client: Session Metadata (ServerName, Map, Mode, Players)
    Client->>Host: JoinLANSessionByIndex() / JoinByIPAddress()
    Host-->>Client: Resolved Connect String (IP:7777)
    Client->>Host: ClientTravel -> L_Lobby -> Replicate AOEFLobbyGameState
```

## 2. Session Lifecycle State Machine

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> CreatingSession : HostLANSession()
    CreatingSession --> Hosting : OnCreateSessionComplete(true) -> OpenLevel(?listen)
    CreatingSession --> Error : OnCreateSessionComplete(false)
    Idle --> SearchingSessions : FindLANSessions()
    SearchingSessions --> Idle : OnFindSessionsComplete()
    Idle --> JoiningSession : JoinLANSessionByIndex()
    Idle --> ConnectingByIP : JoinByIPAddress()
    JoiningSession --> Connected : ClientTravel()
    ConnectingByIP --> Connected : Travel Succeeded
    ConnectingByIP --> Error : Timeout (15s) / TravelFailure
    Hosting --> Disconnecting : LeaveSessionAndReturnToMenu()
    Connected --> Disconnecting : LeaveSessionAndReturnToMenu() / NetworkFailure
    Disconnecting --> Idle : OnDestroySessionComplete -> MainMenu
    Error --> Idle : Reset / Retry
```

- **Safe Session Replacement:** If `HostLANSession()` is called while an existing `NAME_GameSession` exists, `UOEFSessionSubsystem` sets `bCreateSessionOnDestroy = true`, calls `DestroySession()`, and waits for `HandleDestroySessionComplete` before calling `CreateSessionInternal()`.
- **Connection Status & Error Handling:** `OnConnectionStatusChanged(EOEFConnectionState, FString)` broadcasts human-readable status messages (`"Creating LAN session..."`, `"Connecting to 192.168.1.42:7777..."`, `"Connection timed out..."`, etc.).
- **Disconnect & Failure Recovery:** `UOEFSessionSubsystem` binds `GEngine->OnNetworkFailure()` and `GEngine->OnTravelFailure()` to catch host disconnects, timeouts, and packet failures, destroy stale sessions, and return the client to `L_MainMenu`.

## 3. Server-Authoritative Multiplayer Lobby
- **`AOEFLobbyGameMode`:**
  - `PreLogin`: Rejects incoming clients if the match is already starting or if `PlayerArray.Num() >= MaxPlayers` (2–16).
  - `PostLogin`: Marks the listen-server local player as Host (`AOEFPlayerState::SetIsHost(true)`), assigns a balanced `EOEFTeam`, and synchronizes `AOEFLobbyGameState`.
  - `Logout`: Updates player list and re-evaluates `bAllPlayersReady`.
  - **Host-Only Authority:** `HandleHostUpdateSettings` and `HandleHostStartMatch` verify `IsHostController()` on the server and reject unauthorized client requests via `ClientReceiveStatusMessage`.
- **`AOEFLobbyGameState`:** Replicates `LobbyServerName`, `SelectedMapName`, `SelectedGameMode`, `MaxPlayers`, `MatchDurationSeconds`, `bAutoBalanceTeams`, and `bAllPlayersReady`, firing `OnLobbyStateUpdated` for UMG UI bindings.

## 4. Network Configuration (`DefaultEngine.ini`)
- `DefaultPlatformService=Null` (`[OnlineSubsystem]` & `[/Script/OnlineSubsystem.OnlineSubsystem]`)
- `NetServerMaxTickRate=60`, `LanServerMaxTickRate=60`
- `ConnectionTimeout=30.0`, `InitialConnectTimeout=30.0`
- `MaxClientRate=100000`, `TotalNetBandwidth=3200000` (tuned for 16 players on LAN)

## 5. Windows Firewall & Adapter Requirements
- **Firewall Ports (Private Profile):** Allow inbound **UDP 7777** (game traffic) and **UDP 14001** (`OnlineSubsystemNull` LAN query).
- **Multiple Network Adapters:** VPNs (Hamachi, WireGuard, OpenVPN) or Hyper-V/WSL virtual adapters can intercept UDP broadcast discovery. Disable unused virtual adapters or use **Join by IP** (`127.0.0.1` for local loopback testing, or the host's LAN IPv4 address).
- **Wi-Fi AP/Client Isolation:** Must be disabled on the local router for peer-to-peer LAN discovery.

## 6. Cross-Platform LAN & Version Compatibility
- See [Docs/CrossPlatform/CROSS_PLATFORM_NETWORKING.md](file:///home/am-pc-16/Downloads/MOH/OperationEuropeanFront/Docs/CrossPlatform/CROSS_PLATFORM_NETWORKING.md) for Windows/Linux/macOS broadcast differences, `OEFVersionInfo.h` version checking, session expiration, and host migration limitations.

## 7. Local & Multi-PC Testing Procedure
1. **Local Multi-Instance (Single PC, Windows UE5):**
   - In Unreal Editor: Set **Play Mode → Play As Listen Server**, **Number of Players = 2–4**, and test `HostLANSession` / `FindLANSessions` / `JoinByIPAddress("127.0.0.1", 7777)`, lobby ready toggles, host-only start, and client disconnect.
   - Or launch two standalone Windows processes: `OperationEuropeanFront.exe /Game/Maps/L_MainMenu -windowed -ResX=1280 -ResY=720`.
2. **Physical Multi-PC LAN Testing:**
   - Connect 2 to 16 Windows PCs to the same Ethernet switch or Wi-Fi router without internet access, apply the Windows Firewall rules, and execute `TEST 1` through `TEST 14` in [TESTING_PLAN.md](file:///home/am-pc-16/Downloads/MOH/OperationEuropeanFront/Docs/TESTING_PLAN.md).
