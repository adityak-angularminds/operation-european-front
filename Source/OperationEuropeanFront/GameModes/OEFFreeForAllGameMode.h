#pragma once

#include "CoreMinimal.h"
#include "GameModes/OEFMatchGameModeBase.h"
#include "OEFFreeForAllGameMode.generated.h"

/**
 * Server-authoritative Free For All GameMode.
 * Every player competes individually using neutral spawn points.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFFreeForAllGameMode : public AOEFMatchGameModeBase
{
	GENERATED_BODY()

public:
	AOEFFreeForAllGameMode();

	virtual void StartPlay() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void NotifyPlayerKilled(AController* VictimController, AController* KillerController) override;

protected:
	virtual bool ShouldUseTeamSpawns() const override { return false; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|FFA")
	int32 KillLimit = 25;
};
