# Cross-Platform Networking

## 1. Protocol & Ports
- **Game Traffic:** `IpNetDriver` over **UDP 7777** (identical packet serialization across Windows, Linux, and macOS).
- **LAN Discovery:** `OnlineSubsystemNull` UDP broadcast on **UDP 14001** (`bIsLANMatch = true`, zero internet required).
- **Version Enforcement (`OEFVersionInfo.h`):**
  - `GameVersion`: `0.2.0-crossplatform`
  - `ProtocolVersion`: `1`
  - `ContentVersion`: `1`
  - Checked client-side before `JoinSession` and server-side in `AOEFGameModeBase::PreLogin` for both LAN Browser and Manual IP (`?proto=1&content=1`). Incompatible clients receive `"Your game version is incompatible with this server."`.

## 2. Session Expiration & Discovery
- `UOEFSessionSubsystem` records `LastSeenTimeSeconds` for each discovered session and prunes stale entries older than `SessionExpirationSeconds` (`15.0s`) via `GetActiveDiscoveredSessions()`.
- `FOEFSessionResult` exposes `HostPlatform` (`Windows`, `Linux`, `Mac`) alongside `ServerName`, `MapName`, `GameModeName`, `CurrentPlayers`, `MaxPlayers`, and `PingMs`.

## 3. OS Broadcast Differences & Fallbacks
- **Windows:** Virtual adapters (Hyper-V, WSL, VPNs) can intercept UDP broadcast `255.255.255.255`.
- **Linux / macOS:** Multi-homed interfaces or strict `ufw`/`pf` firewall rules may drop inbound UDP `14001` broadcast responses.
- **Fallback:** **Manual IP Connection** (`JoinByIPAddress(IPv4, Port)`) bypasses UDP broadcast entirely and connects directly to `IP:Port`.

## 4. Host Migration Limitations
- Player-hosted sessions use a **Listen Server** model. **Seamless host migration is NOT implemented.** If the host disconnects, `GEngine->OnNetworkFailure()` triggers clean client teardown and returns players to `L_MainMenu`.

## 5. Optional Online Multiplayer Extension Boundary
- LAN session discovery, creation, joining, and direct IP travel live in `UOEFSessionSubsystem` with zero cloud dependencies. Future online matchmaking or authentication can be added as a separate `OnlineSubsystem` module without altering LAN gameplay.
