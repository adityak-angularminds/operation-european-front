#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Teams/OEFTypes.h"
#include "OEFFlagActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EOEFFlagState : uint8
{
	AtBase      UMETA(DisplayName = "At Base"),
	Carried     UMETA(DisplayName = "Carried"),
	Dropped     UMETA(DisplayName = "Dropped")
};

/**
 * Replicated Capture The Flag objective actor.
 * Server-authoritative pickup, drop, return, and capture detection.
 */
UCLASS(Blueprintable)
class OPERATIONEUROPEANFRONT_API AOEFFlagActor : public AActor
{
	GENERATED_BODY()

public:
	AOEFFlagActor();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure, Category = "OEF|CTF")
	EOEFTeam GetOwningTeam() const { return OwningTeam; }

	UFUNCTION(BlueprintPure, Category = "OEF|CTF")
	EOEFFlagState GetFlagState() const { return FlagState; }

	void ReturnToBase();
	void DropFlag();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OEF|CTF")
	TObjectPtr<USphereComponent> TriggerSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OEF|CTF")
	TObjectPtr<UStaticMeshComponent> FlagMesh;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "OEF|CTF")
	EOEFTeam OwningTeam = EOEFTeam::Allied;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|CTF")
	EOEFFlagState FlagState = EOEFFlagState::AtBase;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|CTF")
	TObjectPtr<APawn> CarrierPawn;

private:
	FTransform BaseTransform;
};
