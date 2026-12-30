#pragma once

#include "CoreMinimal.h"
#include "GameModes/OEFGameStateBase.h"
#include "Teams/OEFTypes.h"
#include "OEFLobbyGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOEFOnLobbyStateUpdated);

/**
 * Replicated lobby state synchronized to all connected LAN clients.
 * Broadcasts OnLobbyStateUpdated when settings, player readiness, or counts change.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFLobbyGameState : public AOEFGameStateBase
{
	GENERATED_BODY()

public:
	AOEFLobbyGameState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void AddPlayerState(APlayerState* PlayerState) override;
	virtual void RemovePlayerState(APlayerState* PlayerState) override;

	void ApplyLobbySettings(const FOEFHostSettings& Settings);
	void SetAllPlayersReady(bool bReady);
	void NotifyLobbyUpdated();

	UFUNCTION(BlueprintPure, Category = "OEF|Lobby")
	FString GetLobbyServerName() const { return LobbyServerName; }

	UFUNCTION(BlueprintPure, Category = "OEF|Lobby")
	FString GetSelectedMapName() const { return SelectedMapName; }

	UFUNCTION(BlueprintPure, Category = "OEF|Lobby")
	EOEFGameModeType GetSelectedGameMode() const { return SelectedGameMode; }

	UFUNCTION(BlueprintPure, Category = "OEF|Lobby")
	int32 GetMaxPlayers() const { return MaxPlayers; }

	UFUNCTION(BlueprintPure, Category = "OEF|Lobby")
	int32 GetMatchDurationSeconds() const { return MatchDurationSeconds; }

	UFUNCTION(BlueprintPure, Category = "OEF|Lobby")
	bool IsAutoBalanceTeams() const { return bAutoBalanceTeams; }

	UFUNCTION(BlueprintPure, Category = "OEF|Lobby")
	bool AreAllPlayersReady() const { return bAllPlayersReady; }

	UPROPERTY(BlueprintAssignable, Category = "OEF|Lobby")
	FOEFOnLobbyStateUpdated OnLobbyStateUpdated;

protected:
	UFUNCTION()
	void OnRep_LobbySettings();

	UPROPERTY(ReplicatedUsing = OnRep_LobbySettings, BlueprintReadOnly, Category = "OEF|Lobby")
	FString LobbyServerName = TEXT("European Front LAN Server");

	UPROPERTY(ReplicatedUsing = OnRep_LobbySettings, BlueprintReadOnly, Category = "OEF|Lobby")
	FString SelectedMapName = TEXT("L_EuropeanVillage");

	UPROPERTY(ReplicatedUsing = OnRep_LobbySettings, BlueprintReadOnly, Category = "OEF|Lobby")
	EOEFGameModeType SelectedGameMode = EOEFGameModeType::TeamDeathmatch;

	UPROPERTY(ReplicatedUsing = OnRep_LobbySettings, BlueprintReadOnly, Category = "OEF|Lobby")
	int32 MaxPlayers = 16;

	UPROPERTY(ReplicatedUsing = OnRep_LobbySettings, BlueprintReadOnly, Category = "OEF|Lobby")
	int32 MatchDurationSeconds = 600;

	UPROPERTY(ReplicatedUsing = OnRep_LobbySettings, BlueprintReadOnly, Category = "OEF|Lobby")
	bool bAutoBalanceTeams = true;

	UPROPERTY(ReplicatedUsing = OnRep_LobbySettings, BlueprintReadOnly, Category = "OEF|Lobby")
	bool bAllPlayersReady = false;
};
