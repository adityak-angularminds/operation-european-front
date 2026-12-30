# Multiplayer Setup Guide (LAN)

## 1. Network Prerequisites
- All PCs must be connected to the **same local network** (same router/switch via Wi-Fi or Ethernet, same IPv4 subnet such as `192.168.1.x`).
- **No internet connection is required.**
- Ensure Windows Network Profile is set to **Private** (not Public) on all machines.

## 2. Windows Firewall Configuration
When launching the game for the first time on Windows 10/11, click **Allow access** on the Windows Defender Firewall prompt for Private networks.

If clients cannot see or join the host, manually allow ports on the host PC:
- **UDP 7777** (Unreal Engine game traffic)
- **UDP 14001** (`OnlineSubsystemNull` LAN session discovery)

PowerShell (Run as Administrator):
```powershell
New-NetFirewallRule -DisplayName "OEF LAN Game (UDP 7777)" -Direction Inbound -Protocol UDP -LocalPort 7777 -Action Allow -Profile Private
New-NetFirewallRule -DisplayName "OEF LAN Discovery (UDP 14001)" -Direction Inbound -Protocol UDP -LocalPort 14001 -Action Allow -Profile Private
```

## 3. How to Host a Game
1. Launch **Operation: European Front**.
2. Click **Play LAN** → **Host Game**.
3. Configure Server Name, Map, Game Mode, Max Players (2–16), and Match Duration.
4. Click **Create Session** to enter the Multiplayer Lobby.
5. Wait for players to join and ready up, then click **Start Match**.

## 4. How to Join a Game
- **Via Server Browser:** Click **Play LAN** → **Find Games** → **Refresh**, select a server, and click **Join**.
- **Via Direct IP:** Click **Play LAN** → **Join by IP**, enter the host's local IPv4 address (e.g., `192.168.1.42`) and port (`7777`), then click **Connect**.

## 5. Troubleshooting
- **Server not appearing in browser:** Disable VPN/Hyper-V/WSL virtual network adapters on both PCs, or use **Join by IP**.
- **Connection timed out:** Verify host firewall allows UDP 7777 and confirm both PCs can `ping` each other.
- **Wi-Fi Client Isolation:** Ensure router AP/Client Isolation is disabled.
