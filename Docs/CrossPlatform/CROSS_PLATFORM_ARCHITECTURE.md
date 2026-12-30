# Cross-Platform Architecture

## 1. Design Principles
**Operation: European Front** uses a single, platform-independent Unreal Engine 5.4 C++ codebase across **Windows 10/11**, **Linux**, **macOS**, and **Steam Deck (Linux/Proton or native Linux)**:
- **Zero Platform-Specific Gameplay Logic:** Movement (`UOEFCharacterMovementComponent`), combat (`UOEFCombatComponent`), health (`UOEFHealthComponent`), and all 4 GameModes use standard Unreal Engine APIs with identical serialization and server authority.
- **Isolated Platform Rendering & Input:** Platform-specific RHI defaults live in `Config/Windows/WindowsEngine.ini` (DX12/DX11), `Config/Linux/LinuxEngine.ini` (Vulkan), and `Config/Mac/MacEngine.ini` (Metal).
- **Consistent Networking:** All platforms communicate via `IpNetDriver` (UDP `7777`) and `OnlineSubsystemNull` (UDP `14001`), with version enforcement via [OEFVersionInfo.h](file:///home/am-pc-16/Downloads/MOH/OperationEuropeanFront/Source/OperationEuropeanFront/Networking/OEFVersionInfo.h).

## 2. Architecture Diagram

```mermaid
flowchart TB
    subgraph Shared["Platform-Independent C++ Core"]
        GI["UOEFGameInstance"]
        Net["UOEFSessionSubsystem (LAN + Version Check)"]
        GM["AOEFMatchGameModeBase / TDM / FFA / CTF / OBJ"]
        Char["AOEFCharacter + Movement + Combat + Health"]
    end

    subgraph Configs["Isolated Platform Configs"]
        Win["Config/Windows (DX12 / DX11)"]
        Lin["Config/Linux (Vulkan SM5/SM6)"]
        Mac["Config/Mac (Metal SM5/SM6)"]
    end

    GI --> Net
    Net --> GM
    GM --> Char
    Configs --> Shared
```
