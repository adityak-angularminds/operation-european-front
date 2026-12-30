#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Teams/OEFTypes.h"
#include "OEFGameStateBase.generated.h"

class AOEFPlayerState;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOEFOnMatchEnded, EOEFTeam, WinningTeam);

/**
 * Replicated match state for Operation: European Front.
 * Synchronizes match phase, team scores, match timer, kill limit, and sorted scoreboard.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	AOEFGameStateBase();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure, Category = "OEF|Match")
	EOEFMatchPhase GetMatchPhase() const { return MatchPhase; }

	UFUNCTION(BlueprintPure, Category = "OEF|Match")
	int32 GetAlliedScore() const { return AlliedScore; }

	UFUNCTION(BlueprintPure, Category = "OEF|Match")
	int32 GetAxisScore() const { return AxisScore; }

	UFUNCTION(BlueprintPure, Category = "OEF|Match")
	float GetRemainingMatchTime() const { return RemainingMatchTime; }

	UFUNCTION(BlueprintPure, Category = "OEF|Match")
	int32 GetKillLimit() const { return KillLimit; }

	UFUNCTION(BlueprintPure, Category = "OEF|Match")
	EOEFTeam GetWinningTeam() const { return WinningTeam; }

	UFUNCTION(BlueprintPure, Category = "OEF|Scoreboard")
	TArray<AOEFPlayerState*> GetSortedScoreboard(EOEFTeam FilterTeam = EOEFTeam::None) const;

	void SetMatchPhase(EOEFMatchPhase NewPhase);
	void AddTeamScore(EOEFTeam Team, int32 Delta);
	void SetRemainingMatchTime(float NewSeconds);
	void SetKillLimit(int32 NewKillLimit);
	void SetWinningTeam(EOEFTeam NewWinningTeam);

	UPROPERTY(BlueprintAssignable, Category = "OEF|Match")
	FOEFOnMatchEnded OnMatchEnded;

protected:
	UFUNCTION()
	void OnRep_WinningTeam();

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Match")
	EOEFMatchPhase MatchPhase = EOEFMatchPhase::Lobby;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Match")
	int32 AlliedScore = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Match")
	int32 AxisScore = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Match")
	float RemainingMatchTime = 600.0f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Match")
	int32 KillLimit = 50;

	UPROPERTY(ReplicatedUsing = OnRep_WinningTeam, BlueprintReadOnly, Category = "OEF|Match")
	EOEFTeam WinningTeam = EOEFTeam::None;
};
