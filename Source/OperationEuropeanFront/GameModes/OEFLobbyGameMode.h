#pragma once

#include "CoreMinimal.h"
#include "GameModes/OEFGameModeBase.h"
#include "Teams/OEFTypes.h"
#include "OEFLobbyGameMode.generated.h"

class AOEFPlayerController;

/**
 * Server-authoritative Multiplayer Lobby GameMode.
 * Enforces max player limits, assigns teams, validates host-only settings/start,
 * and handles seamless travel to the selected match map.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFLobbyGameMode : public AOEFGameModeBase
{
	GENERATED_BODY()

public:
	AOEFLobbyGameMode();

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage) override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;

	void HandleSetPlayerReady(AOEFPlayerController* RequestingPlayer, bool bNewReady);
	void HandleRequestTeamSwitch(AOEFPlayerController* RequestingPlayer, EOEFTeam RequestedTeam);
	void HandleHostUpdateSettings(AOEFPlayerController* RequestingPlayer, const FOEFHostSettings& NewSettings);
	void HandleHostStartMatch(AOEFPlayerController* RequestingPlayer);

protected:
	bool IsHostController(const AOEFPlayerController* PC) const;
	void EvaluateAllPlayersReady();
	FString ResolveMapTravelPath(const FString& MapShortName) const;
	FString ResolveGameModeClassPath(EOEFGameModeType Mode) const;

	UPROPERTY(EditDefaultsOnly, Category = "OEF|Lobby")
	int32 MinPlayersToStart = 1;

private:
	bool bMatchStarting = false;
};
