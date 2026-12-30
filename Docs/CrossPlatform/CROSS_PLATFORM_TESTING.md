# Cross-Platform Testing Matrix

**No scenario may be marked Passed without actual execution on real or packaged builds.**

| Scenario | Host | Client | Status | Result |
| :--- | :--- | :--- | :--- | :--- |
| **CP-01** | Windows | Windows | `Not Run` | Pending Win64 build |
| **CP-02** | Windows | Linux | `Not Run` | Pending Win64 + Linux builds |
| **CP-03** | Windows | macOS | `Not Run` | Pending Win64 + Mac builds |
| **CP-04** | Linux | Windows | `Not Run` | Pending Linux + Win64 builds |
| **CP-05** | Linux | Linux | `Not Run` | Pending Linux build |
| **CP-06** | Linux | macOS | `Not Run` | Pending Linux + Mac builds |
| **CP-07** | macOS | Windows | `Not Run` | Pending Mac + Win64 builds |
| **CP-08** | macOS | Linux | `Not Run` | Pending Mac + Linux builds |
| **CP-09** | macOS | macOS | `Not Run` | Pending Mac build |
| **CP-10** | Any | Incompatible Version | `Not Run` | Verify `"Your game version is incompatible with this server."` |

Each host/client pair must verify: LAN discovery, Manual IP joining, session creation, character/movement/combat replication, team selection, respawning, scoreboard, match completion, and disconnect handling.
