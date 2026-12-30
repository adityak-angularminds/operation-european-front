# Game Design Document (GDD)

## 1. Game Concept
**Operation: European Front** is an original, grounded WWII-inspired third-person LAN multiplayer shooter. Designed around squad-level tactical skirmishes for 2–16 players, it emphasizes clear silhouettes, responsive third-person movement, readable combat feedback, and reliable local network play. All characters, maps, weapons, factions, and audio are 100% original.

## 2. Core Gameplay Loop
1. **Launch & Connect:** Players launch the game, enter the Main Menu, and choose **Play LAN** to either Host a match, Browse LAN games, or Join by IP.
2. **Lobby & Teams:** Players gather in the multiplayer lobby, select/auto-balance into **Allied Forces** or **Axis Forces**, customize soldier uniform/loadout, and toggle Ready.
3. **Deploy & Fight:** Host starts the match; players spawn at team-appropriate points and fight using period-inspired fictionalized rifles, SMGs, LMGs, and sidearms.
4. **Score & Victory:** Server tracks kills, deaths, captures, or objective control time until the score limit or match timer expires, then displays the Post-Match Summary before returning to the Lobby.

## 3. Factions (Teams)
- **Allied Forces:** Olive-drab & khaki field uniforms, Allied UI accent (Steel Blue `#3A6EA5`).
- **Axis Forces:** Field-grey & charcoal uniforms, Axis UI accent (Crimson `#A53A3A`).
- **Team Rules:** Auto-balancing at join; unrestricted mid-match team switching is disabled to prevent stacking.

## 4. Game Modes
| Mode | Teams | Win Condition |
| :--- | :--- | :--- |
| **Team Deathmatch (TDM)** | Allied vs. Axis | First team to reach kill limit or highest score when timer ends |
| **Free For All (FFA)** | Individual | First player to reach kill limit or highest individual score |
| **Capture The Flag (CTF)** | Allied vs. Axis | Most flag captures before timer expires or capture limit reached |
| **Objective Control (OBJ)** | Allied vs. Axis | Hold designated control zones to accumulate team score |

## 5. Characters & Progression (Match-Scoped)
- Original WWII-inspired soldier rigs with selectable uniform variants per faction.
- Modular fictionalized weapon categories:
  - Service Rifle (semi-auto / bolt-action)
  - Submachine Gun (close-quarters automatic)
  - Light Machine Gun (suppressive fire)
  - Sidearm (backup pistol)
- Match-scoped scoreboard progression (Kills, Deaths, Assists/Captures, Score, Ping).
