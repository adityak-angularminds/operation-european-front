# UI/UX Document

## 1. Visual Direction
Modern military-inspired interface: clean stenciled headers, muted olive/slate panels, high-contrast typography, and faction color coding (Allied Steel Blue `#3A6EA5`, Axis Crimson `#A53A3A`). Full mouse, keyboard, and **gamepad D-Pad / Left Stick navigation** with visible focus indicators and automatic KBM/Controller prompt switching (`UOEFInputDeviceSubsystem`).

## 2. Screen Flow

```mermaid
flowchart LR
    MainMenu["Main Menu"] --> PlayLAN["LAN Menu"]
    MainMenu --> Settings["Settings"]
    MainMenu --> Credits["Credits"]
    PlayLAN --> HostMenu["Host Game"]
    PlayLAN --> ServerBrowser["Server Browser"]
    PlayLAN --> JoinIP["Join by IP"]
    HostMenu --> Lobby["Multiplayer Lobby"]
    ServerBrowser --> Lobby
    JoinIP --> Lobby
    Lobby --> InGame["In-Game HUD"]
    InGame --> Pause["Pause Menu"]
    InGame --> Scoreboard["Scoreboard (Tab)"]
```

## 3. Screen Specifications
- **Main Menu:** Play LAN, Settings, Credits, Exit.
- **LAN Menu:** Host Game, Find Games, Join by IP, Back.
- **Host Menu:** Server Name, Map Selection, Game Mode Selection, Max Players (2–16), Match Duration, Auto-Balance toggle, Create Session.
- **Server Browser:** Columns for Server Name, Host Name, Map, Game Mode, Players (`Current/Max`), Ping; Refresh & Join buttons.
- **Multiplayer Lobby:** Game Title, Host Info, Connected Player List (Name, Team, Ready Status), Max Players, Selected Map & Mode, Ready Toggle, Leave Lobby, Host-Only Start Match & Settings.
- **In-Game HUD:** Health bar, Ammo (magazine/reserve), Team Scores, Match Timer, Objective status, Kill feed / Status notifications.
- **Scoreboard (`Tab`):** Player Name, Team, Kills, Deaths, Score, Ping.
- **Pause Menu (`Esc`):** Resume, Settings, Return to Lobby, Exit Game.
