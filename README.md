# OPERATION: EUROPEAN FRONT

An original WWII-inspired third-person LAN multiplayer shooter built with Unreal Engine 5 (C++ & Blueprints) for **Windows 10/11, Linux, macOS, and Steam Deck**, supporting 2–16 players over local Wi-Fi or Ethernet with zero internet requirement.

## Current Status
- **Phase:** Cross-Platform Architecture & Core C++ Implemented (Awaiting UE5 Toolchains for Win64/Linux/Mac Builds)
- **Target Engine:** Unreal Engine 5.4 (`Windows`, `Linux`, `Mac`)
- **Build Status:** Not yet compiled (UE 5.4, Clang, Visual Studio 2022/WinSDK, and Xcode/macOS not installed in current workspace)

See [DEVELOPMENT_STATUS.md](DEVELOPMENT_STATUS.md) and [Docs/CrossPlatform/CROSS_PLATFORM_ARCHITECTURE.md](Docs/CrossPlatform/CROSS_PLATFORM_ARCHITECTURE.md) for full details.

## Key Features (Planned & Architected)
- **Third-Person Only Tactical Gameplay:** Shoulder camera, adjustable distance, collision handling, smooth movement transitions (walk, run, sprint, crouch, jump).
- **Server-Authoritative LAN Multiplayer (2–16 Players):** `OnlineSubsystemNull` LAN session hosting & discovery, manual IP connection, dedicated server target support.
- **Factions:** Allied Forces vs. Axis Forces with team balancing and team-specific UI.
- **4 Game Modes:** Team Deathmatch, Free For All, Capture The Flag, Objective Control.
- **4 Original Maps:** European Village, Forest Battlefield, Destroyed City, Military Base.

## Documentation Index
All technical and design documentation resides in [`Docs/`](Docs/README.md) and [`Docs/INDEX.md`](Docs/INDEX.md).
