#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OEFHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOEFOnHealthChanged, UOEFHealthComponent*, HealthComp, float, NewHealth, float, MaxHealth, AController*, InstigatedBy);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOEFOnDeath, AController*, VictimController, AController*, KillerController);

/**
 * Server-authoritative health and damage component.
 * Replicates health and death state to all clients.
 */
UCLASS(ClassGroup=(OEF), meta=(BlueprintSpawnableComponent))
class OPERATIONEUROPEANFRONT_API UOEFHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UOEFHealthComponent();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintPure, Category = "OEF|Health")
	float GetHealth() const { return CurrentHealth; }

	UFUNCTION(BlueprintPure, Category = "OEF|Health")
	float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "OEF|Health")
	float GetHealthNormalized() const { return (MaxHealth > 0.0f) ? (CurrentHealth / MaxHealth) : 0.0f; }

	UFUNCTION(BlueprintPure, Category = "OEF|Health")
	bool IsDead() const { return bIsDead; }

	void ResetHealth();

	UPROPERTY(BlueprintAssignable, Category = "OEF|Health")
	FOEFOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "OEF|Health")
	FOEFOnDeath OnDeath;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser);

	UFUNCTION()
	void OnRep_CurrentHealth(float OldHealth);

	UFUNCTION()
	void OnRep_IsDead();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Health", meta = (ClampMin = "1.0"))
	float MaxHealth = 100.0f;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentHealth, BlueprintReadOnly, Category = "OEF|Health")
	float CurrentHealth = 100.0f;

	UPROPERTY(ReplicatedUsing = OnRep_IsDead, BlueprintReadOnly, Category = "OEF|Health")
	bool bIsDead = false;
};
