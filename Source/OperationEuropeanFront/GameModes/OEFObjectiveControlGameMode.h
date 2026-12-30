#pragma once

#include "CoreMinimal.h"
#include "GameModes/OEFMatchGameModeBase.h"
#include "OEFObjectiveControlGameMode.generated.h"

/**
 * Server-authoritative Objective Control GameMode.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFObjectiveControlGameMode : public AOEFMatchGameModeBase
{
	GENERATED_BODY()

public:
	AOEFObjectiveControlGameMode();

	virtual void StartPlay() override;
	void AddObjectiveControlPoints(EOEFTeam ControllingTeam, int32 Points);

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Objective")
	int32 ScoreLimit = 200;
};
