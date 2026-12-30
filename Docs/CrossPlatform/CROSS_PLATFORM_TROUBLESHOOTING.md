# Cross-Platform Troubleshooting

## 1. LAN Discovery Not Finding Sessions Across OSes
- **Symptom:** Windows host is invisible to Linux/macOS client (or vice versa) in Server Browser.
- **Fixes:**
  1. Ensure all machines are on the same IPv4 subnet (e.g., `192.168.1.x`) with router AP/Client Isolation **disabled**.
  2. **Windows:** Allow UDP `7777` and `14001` on the Private firewall profile; disable Hyper-V/WSL/VPN virtual adapters.
  3. **Linux (`ufw`):** `sudo ufw allow 7777/udp && sudo ufw allow 14001/udp`
  4. **macOS:** Allow incoming connections for `OperationEuropeanFront.app` in **System Settings → Network → Firewall**.
  5. **Fallback:** Use **Join by IP** with the host's local IPv4 address and port `7777`.

## 2. Version Mismatch Error
- **Symptom:** `"Your game version is incompatible with this server."`
- **Fix:** Ensure all Windows, Linux, and macOS clients are built from the exact same `OEFVersionInfo.h` (`ProtocolVersion` and `ContentVersion`).
