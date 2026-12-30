# Testing Plan

All test scenarios below must be executed on actual Windows 10/11 hardware over local Wi-Fi and Ethernet once the UE5 project is compiled. **No scenario may be marked Passed until actually executed and observed.**

## 1. Test Categories
- **Unit & Component Tests:** Unreal Automation Framework tests in `Tests/` for team balancing, damage clamping, and session config validation.
- **Multiplayer & LAN Tests:** 2–16 player local network verification.
- **Performance Tests:** Frame rate (target 60+ FPS) and network bandwidth profiling with 16 players.

## 2. Required LAN Multiplayer Test Matrix

| ID | Scenario | Target Players | Status | Actual Result |
| :--- | :--- | :--- | :--- | :--- |
| **TEST 1** | One computer hosts and another joins | 2 | `Not Run` | Pending UE5 Windows build |
| **TEST 2** | Four computers connect to the same session | 4 | `Not Run` | Pending UE5 Windows build |
| **TEST 3** | Eight computers connect to the same session | 8 | `Not Run` | Pending UE5 Windows build |
| **TEST 4** | Sixteen computers connect to the same session | 16 | `Not Run` | Pending UE5 Windows build |
| **TEST 5** | Player disconnects during a match | 2+ | `Not Run` | Pending UE5 Windows build |
| **TEST 6** | Host disconnects | 2+ | `Not Run` | Pending UE5 Windows build |
| **TEST 7** | Two players join simultaneously | 3+ | `Not Run` | Pending UE5 Windows build |
| **TEST 8** | Player respawning | 2+ | `Not Run` | Pending UE5 Windows build |
| **TEST 9** | Team balancing | 2–16 | `Not Run` | Pending UE5 Windows build |
| **TEST 10** | All game modes (TDM, FFA, CTF, OBJ) | 2–16 | `Not Run` | Pending UE5 Windows build |
| **TEST 11** | LAN discovery on Wi-Fi | 2+ | `Not Run` | Pending UE5 Windows build |
| **TEST 12** | LAN discovery on Ethernet | 2+ | `Not Run` | Pending UE5 Windows build |
| **TEST 13** | Manual IP connection | 2+ | `Not Run` | Pending UE5 Windows build |
| **TEST 14** | Windows firewall troubleshooting | 2+ | `Not Run` | Pending UE5 Windows build |
