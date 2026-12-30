#pragma once

#include "CoreMinimal.h"
#include "GameModes/OEFMatchGameModeBase.h"
#include "OEFCaptureTheFlagGameMode.generated.h"

/**
 * Server-authoritative Capture The Flag GameMode.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFCaptureTheFlagGameMode : public AOEFMatchGameModeBase
{
	GENERATED_BODY()

public:
	AOEFCaptureTheFlagGameMode();

	virtual void StartPlay() override;
	virtual void NotifyPlayerKilled(AController* VictimController, AController* KillerController) override;

	void TryScoreFlagCapture(APawn* CarrierPawn, EOEFTeam CapturingTeam);

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|CTF")
	int32 CaptureLimit = 3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|CTF")
	int32 PointsPerCapture = 250;
};
