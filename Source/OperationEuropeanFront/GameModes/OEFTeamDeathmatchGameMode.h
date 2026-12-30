#pragma once

#include "CoreMinimal.h"
#include "GameModes/OEFMatchGameModeBase.h"
#include "OEFTeamDeathmatchGameMode.generated.h"

/**
 * Server-authoritative Team Deathmatch GameMode.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFTeamDeathmatchGameMode : public AOEFMatchGameModeBase
{
	GENERATED_BODY()

public:
	AOEFTeamDeathmatchGameMode();

	virtual void StartPlay() override;
	virtual void NotifyPlayerKilled(AController* VictimController, AController* KillerController) override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|TDM")
	int32 KillLimit = 50;
};
