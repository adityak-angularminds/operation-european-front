# LAN Networking Checklist

- [x] `OnlineSubsystemNull` configured in `DefaultEngine.ini` (zero internet dependency)
- [x] `UOEFSessionSubsystem` implements Host, Find, Join, Destroy, and Manual IPv4+Port travel
- [x] Async destroy-before-create guard (`bCreateSessionOnDestroy`) implemented
- [x] `GEngine->OnNetworkFailure` and `OnTravelFailure` recovery implemented
- [x] `OEFVersionInfo.h` version compatibility enforced on LAN Browser & Manual IP joins
- [x] `AOEFLobbyGameMode` enforces `MaxPlayers` (2–16) and host-only settings/start RPCs
- [ ] Wi-Fi & Ethernet LAN discovery verified on physical PCs (`TEST 11`–`TEST 12`)
- [ ] Manual IP connection & Windows Firewall rules verified (`TEST 13`–`TEST 14`)
