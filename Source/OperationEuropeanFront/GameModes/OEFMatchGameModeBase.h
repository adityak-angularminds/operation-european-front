#pragma once

#include "CoreMinimal.h"
#include "GameModes/OEFGameModeBase.h"
#include "OEFMatchGameModeBase.generated.h"

/**
 * Shared server-authoritative base class for all active match GameModes
 * (TDM, FFA, CTF, Objective Control).
 * Provides optimized enemy-aware spawn selection, match timer, respawn queue, and post-match handling.
 */
UCLASS(Abstract)
class OPERATIONEUROPEANFRONT_API AOEFMatchGameModeBase : public AOEFGameModeBase
{
	GENERATED_BODY()

public:
	AOEFMatchGameModeBase();

	virtual void StartPlay() override;
	virtual AActor* FindPlayerStart_Implementation(AController* Player, const FString& IncomingName) override;
	virtual void Logout(AController* Exiting) override;

	virtual void NotifyPlayerKilled(AController* VictimController, AController* KillerController);

protected:
	virtual void OnMatchTimerExpired();
	virtual bool ShouldUseTeamSpawns() const { return true; }

	void TickMatchTimer();
	void ScheduleRespawn(AController* PlayerToRespawn);
	void RespawnPlayer(AController* PlayerToRespawn);
	void EndMatch(EOEFTeam WinningTeam);
	EOEFTeam DetermineWinnerByScore() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Match")
	float DefaultMatchDurationSeconds = 600.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Match")
	float RespawnDelaySeconds = 4.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Match")
	int32 PointsPerKill = 100;

private:
	float ComputeMinDistanceToEnemies(const FVector& Location, EOEFTeam FriendlyTeam) const;

	FTimerHandle MatchTimerHandle;
	TMap<TWeakObjectPtr<AController>, FTimerHandle> RespawnTimers;
};
