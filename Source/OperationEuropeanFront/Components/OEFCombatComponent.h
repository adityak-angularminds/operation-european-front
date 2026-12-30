#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OEFCombatComponent.generated.h"

class AOEFWeaponBase;
class UOEFHealthComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOEFOnCurrentWeaponChanged, AOEFWeaponBase*, NewWeapon);

/**
 * Modular server-authoritative combat and weapon inventory component.
 * Handles weapon spawning, switching, reloading, and server-validated hitscan firing.
 */
UCLASS(ClassGroup=(OEF), meta=(BlueprintSpawnableComponent))
class OPERATIONEUROPEANFRONT_API UOEFCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UOEFCombatComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "OEF|Combat")
	void FireWeapon();

	UFUNCTION(BlueprintCallable, Category = "OEF|Combat")
	void ReloadWeapon();

	UFUNCTION(BlueprintCallable, Category = "OEF|Combat")
	void SwitchToNextWeapon();

	UFUNCTION(BlueprintCallable, Category = "OEF|Combat")
	void SwitchToPreviousWeapon();

	UFUNCTION(BlueprintPure, Category = "OEF|Combat")
	AOEFWeaponBase* GetCurrentWeapon() const { return CurrentWeapon; }

	void CleanupWeapons();

	UPROPERTY(BlueprintAssignable, Category = "OEF|Combat")
	FOEFOnCurrentWeaponChanged OnCurrentWeaponChanged;

protected:
	virtual void BeginPlay() override;

	void SpawnDefaultWeapons();
	void EquipWeaponAtIndex(int32 NewIndex);
	void CompleteServerReload();

	UFUNCTION(Server, Reliable)
	void ServerFire(const FVector_NetQuantize& TraceStart, const FVector_NetQuantizeNormal& ShootDirection);

	UFUNCTION(Server, Reliable)
	void ServerReload();

	UFUNCTION(Server, Reliable)
	void ServerSwitchWeapon(int32 NewIndex);

	UFUNCTION()
	void OnRep_CurrentWeapon();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Combat")
	TArray<TSubclassOf<AOEFWeaponBase>> DefaultWeaponClasses;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Combat")
	FName WeaponAttachSocketName = FName(TEXT("hand_r_weapon"));

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Combat")
	TArray<TObjectPtr<AOEFWeaponBase>> EquippedWeapons;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentWeapon, BlueprintReadOnly, Category = "OEF|Combat")
	TObjectPtr<AOEFWeaponBase> CurrentWeapon;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Combat")
	int32 CurrentWeaponIndex = 0;

private:
	bool CanOwnerCombatAct() const;
	bool AreSameTeam(const AActor* ActorA, const AActor* ActorB) const;

	double LastFireTimeSeconds = -10.0;
	FTimerHandle ReloadTimerHandle;
};
