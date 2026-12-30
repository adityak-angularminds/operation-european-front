#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weapons/OEFWeaponTypes.h"
#include "OEFWeaponBase.generated.h"

class USkeletalMeshComponent;

/**
 * Replicated modular weapon actor.
 * Separates weapon configuration (FOEFWeaponConfig) from server-authoritative ammo/reload state.
 */
UCLASS(Abstract, Blueprintable)
class OPERATIONEUROPEANFRONT_API AOEFWeaponBase : public AActor
{
	GENERATED_BODY()

public:
	AOEFWeaponBase();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure, Category = "OEF|Weapon")
	const FOEFWeaponConfig& GetWeaponConfig() const { return WeaponConfig; }

	UFUNCTION(BlueprintPure, Category = "OEF|Weapon")
	int32 GetCurrentAmmoInMag() const { return CurrentAmmoInMag; }

	UFUNCTION(BlueprintPure, Category = "OEF|Weapon")
	int32 GetCurrentReserveAmmo() const { return CurrentReserveAmmo; }

	UFUNCTION(BlueprintPure, Category = "OEF|Weapon")
	bool IsReloading() const { return bIsReloading; }

	bool CanFire() const;
	bool CanReload() const;
	void ConsumeAmmo();
	void StartReload();
	void CompleteReload();
	void CancelReload();

	UFUNCTION(NetMulticast, Unreliable)
	void MulticastPlayFireEffects(const FVector_NetQuantize& ImpactPoint, bool bDidHit);

	UFUNCTION(BlueprintImplementableEvent, Category = "OEF|Weapon|Effects")
	void BP_OnWeaponFired(const FVector& ImpactPoint, bool bDidHit);

	UFUNCTION(BlueprintImplementableEvent, Category = "OEF|Weapon|Effects")
	void BP_OnReloadStarted();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OEF|Weapon")
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Weapon")
	FOEFWeaponConfig WeaponConfig;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Weapon")
	int32 CurrentAmmoInMag = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Weapon")
	int32 CurrentReserveAmmo = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Weapon")
	bool bIsReloading = false;
};
