#include "Components/OEFHealthComponent.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"

UOEFHealthComponent::UOEFHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UOEFHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;

	if (GetOwner() && GetOwner()->HasAuthority())
	{
		GetOwner()->OnTakeAnyDamage.AddDynamic(this, &ThisClass::HandleTakeAnyDamage);
	}
}

void UOEFHealthComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UOEFHealthComponent, CurrentHealth);
	DOREPLIFETIME(UOEFHealthComponent, bIsDead);
}

void UOEFHealthComponent::ResetHealth()
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	bIsDead = false;
	CurrentHealth = MaxHealth;
	OnHealthChanged.Broadcast(this, CurrentHealth, MaxHealth, nullptr);
}

void UOEFHealthComponent::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if (bIsDead || Damage <= 0.0f || !GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - Damage, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(this, CurrentHealth, MaxHealth, InstigatedBy);

	if (CurrentHealth <= 0.0f)
	{
		bIsDead = true;
		AController* VictimController = nullptr;
		if (APawn* OwningPawn = Cast<APawn>(GetOwner()))
		{
			VictimController = OwningPawn->GetController();
		}
		OnDeath.Broadcast(VictimController, InstigatedBy);
	}
}

void UOEFHealthComponent::OnRep_CurrentHealth(float OldHealth)
{
	OnHealthChanged.Broadcast(this, CurrentHealth, MaxHealth, nullptr);
}

void UOEFHealthComponent::OnRep_IsDead()
{
	if (bIsDead)
	{
		AController* VictimController = nullptr;
		if (APawn* OwningPawn = Cast<APawn>(GetOwner()))
		{
			VictimController = OwningPawn->GetController();
		}
		OnDeath.Broadcast(VictimController, nullptr);
	}
}
