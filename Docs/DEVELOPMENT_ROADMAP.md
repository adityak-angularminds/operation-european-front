# Development Roadmap

## Phase Overview

| Phase | Name | Dependencies | Status |
| :--- | :--- | :--- | :--- |
| **Phase 1** | Environment inspection and project setup | Workspace | **Complete** (Docs & C++ Skeleton Created; awaiting UE5 install to compile) |
| **Phase 2** | Core architecture and documentation | UE5.4 compile verification | **Complete (Linux UE 5.4.0)** — Editor built (36/36, 0 errors) & Entry map verified headless; Win64/Mac builds pending target hosts |
| **Phase 3** | Third-person player controller | Phase 2 | Pending |
| **Phase 4** | Character animations and camera | Phase 3 | Pending |
| **Phase 5** | Combat and health systems | Phase 4 | Pending |
| **Phase 6** | Multiplayer networking | Phase 5 | Pending |
| **Phase 7** | LAN discovery and session browser | Phase 6 | Pending |
| **Phase 8** | Multiplayer lobby and teams | Phase 7 | Pending |
| **Phase 9** | First playable map (European Village) | Phase 8 | Pending |
| **Phase 10** | Team Deathmatch | Phase 9 | Pending |
| **Phase 11** | Remaining game modes (FFA, CTF, OBJ) | Phase 10 | Pending |
| **Phase 12** | Additional maps (Forest, City, Base) | Phase 11 | Pending |
| **Phase 13** | Audio, UI and graphics polish | Phase 12 | Pending |
| **Phase 14** | Testing and optimization (2–16 players, Cross-Platform) | Phase 13 | Pending |
| **Phase 15** | Windows, Linux & macOS packaging and release preparation | Phase 14 | Pending |

## Milestone Flow

```mermaid
flowchart TD
    P1["Phase 1: Setup & Docs"] --> P2["Phase 2: Compile & Core Architecture"]
    P2 --> P3["Phase 3-5: 3P Controller, Camera & Combat"]
    P3 --> P6["Phase 6-8: LAN Networking, Browser & Lobby"]
    P6 --> P9["Phase 9-10: European Village + TDM Vertical Slice"]
    P9 --> P11["Phase 11-12: Remaining Modes & 3 Maps"]
    P11 --> P13["Phase 13-15: Polish, 16-Player LAN QA & Win64 Package"]
```
