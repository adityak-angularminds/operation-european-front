#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Teams/OEFTypes.h"
#include "OEFObjectiveZone.generated.h"

class USphereComponent;

/**
 * Replicated capture zone for Objective Control.
 * Server evaluates overlapping Allied/Axis players on a 0.5s timer.
 */
UCLASS(Blueprintable)
class OPERATIONEUROPEANFRONT_API AOEFObjectiveZone : public AActor
{
	GENERATED_BODY()

public:
	AOEFObjectiveZone();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure, Category = "OEF|Objective")
	FString GetZoneName() const { return ZoneName; }

	UFUNCTION(BlueprintPure, Category = "OEF|Objective")
	EOEFTeam GetOwningTeam() const { return OwningTeam; }

	UFUNCTION(BlueprintPure, Category = "OEF|Objective")
	float GetCaptureProgress() const { return CaptureProgress; }

protected:
	virtual void BeginPlay() override;
	void EvaluateZoneControl();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OEF|Objective")
	TObjectPtr<USphereComponent> ZoneSphere;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "OEF|Objective")
	FString ZoneName = TEXT("Objective Alpha");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Objective")
	float CaptureStepPerHalfSecond = 0.1f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Objective")
	EOEFTeam OwningTeam = EOEFTeam::None;

	/** -1.0 = Full Axis, 0.0 = Neutral, +1.0 = Full Allied */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Objective")
	float CaptureProgress = 0.0f;

private:
	FTimerHandle ZoneEvalTimerHandle;
};
