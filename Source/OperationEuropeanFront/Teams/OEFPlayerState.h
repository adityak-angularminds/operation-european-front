#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Teams/OEFTypes.h"
#include "OEFPlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOEFOnPlayerLobbyInfoUpdated);

/**
 * Replicated per-player identity, host flag, team, lobby readiness, and combat stats.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AOEFPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure, Category = "OEF|Player")
	EOEFTeam GetTeam() const { return Team; }

	UFUNCTION(BlueprintPure, Category = "OEF|Player")
	bool IsReady() const { return bIsReady; }

	UFUNCTION(BlueprintPure, Category = "OEF|Player")
	bool IsHost() const { return bIsHost; }

	UFUNCTION(BlueprintPure, Category = "OEF|Player")
	int32 GetKills() const { return Kills; }

	UFUNCTION(BlueprintPure, Category = "OEF|Player")
	int32 GetDeaths() const { return Deaths; }

	UFUNCTION(BlueprintPure, Category = "OEF|Player")
	int32 GetPlayerScore() const { return PlayerScore; }

	void SetTeam(EOEFTeam NewTeam);
	void SetReady(bool bReady);
	void SetIsHost(bool bNewIsHost);
	void AddKill();
	void AddDeath();
	void AddPlayerScore(int32 Delta);

	UPROPERTY(BlueprintAssignable, Category = "OEF|Lobby")
	FOEFOnPlayerLobbyInfoUpdated OnPlayerLobbyInfoUpdated;

protected:
	UFUNCTION()
	void OnRep_LobbyInfo();

	UPROPERTY(ReplicatedUsing = OnRep_LobbyInfo, BlueprintReadOnly, Category = "OEF|Player")
	EOEFTeam Team = EOEFTeam::None;

	UPROPERTY(ReplicatedUsing = OnRep_LobbyInfo, BlueprintReadOnly, Category = "OEF|Player")
	bool bIsReady = false;

	UPROPERTY(ReplicatedUsing = OnRep_LobbyInfo, BlueprintReadOnly, Category = "OEF|Player")
	bool bIsHost = false;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Player")
	int32 Kills = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Player")
	int32 Deaths = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Player")
	int32 PlayerScore = 0;
};
