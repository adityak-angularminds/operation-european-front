#include "Components/OEFCombatComponent.h"
#include "Characters/OEFPlayerController.h"
#include "Components/OEFHealthComponent.h"
#include "Teams/OEFPlayerState.h"
#include "Weapons/OEFWeaponBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/Controller.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

UOEFCombatComponent::UOEFCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UOEFCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner() && GetOwner()->HasAuthority())
	{
		SpawnDefaultWeapons();
	}
}

void UOEFCombatComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UOEFCombatComponent, EquippedWeapons);
	DOREPLIFETIME(UOEFCombatComponent, CurrentWeapon);
	DOREPLIFETIME(UOEFCombatComponent, CurrentWeaponIndex);
}

void UOEFCombatComponent::SpawnDefaultWeapons()
{
	ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	if (!OwnerChar || !OwnerChar->HasAuthority())
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = OwnerChar;
	SpawnParams.Instigator = OwnerChar;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	for (const TSubclassOf<AOEFWeaponBase>& WeaponClass : DefaultWeaponClasses)
	{
		if (!WeaponClass)
		{
			continue;
		}

		if (AOEFWeaponBase* Spawned = World->SpawnActor<AOEFWeaponBase>(WeaponClass, FTransform::Identity, SpawnParams))
		{
			Spawned->AttachToComponent(OwnerChar->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, WeaponAttachSocketName);
			Spawned->SetActorHiddenInGame(true);
			EquippedWeapons.Add(Spawned);
		}
	}

	if (EquippedWeapons.Num() > 0)
	{
		EquipWeaponAtIndex(0);
	}
}

void UOEFCombatComponent::EquipWeaponAtIndex(int32 NewIndex)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || !EquippedWeapons.IsValidIndex(NewIndex))
	{
		return;
	}

	if (CurrentWeapon)
	{
		CurrentWeapon->CancelReload();
		GetWorld()->GetTimerManager().ClearTimer(ReloadTimerHandle);
		CurrentWeapon->SetActorHiddenInGame(true);
	}

	CurrentWeaponIndex = NewIndex;
	CurrentWeapon = EquippedWeapons[NewIndex];
	if (CurrentWeapon)
	{
		CurrentWeapon->SetActorHiddenInGame(false);
	}

	OnCurrentWeaponChanged.Broadcast(CurrentWeapon);
}

void UOEFCombatComponent::CleanupWeapons()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(ReloadTimerHandle);
	}

	if (GetOwner() && GetOwner()->HasAuthority())
	{
		for (AOEFWeaponBase* Weapon : EquippedWeapons)
		{
			if (Weapon)
			{
				Weapon->Destroy();
			}
		}
		EquippedWeapons.Empty();
		CurrentWeapon = nullptr;
	}
}

bool UOEFCombatComponent::CanOwnerCombatAct() const
{
	const AActor* OwnerActor = GetOwner();
	if (!OwnerActor)
	{
		return false;
	}

	if (const UOEFHealthComponent* HealthComp = OwnerActor->FindComponentByClass<UOEFHealthComponent>())
	{
		return !HealthComp->IsDead();
	}

	return true;
}

bool UOEFCombatComponent::AreSameTeam(const AActor* ActorA, const AActor* ActorB) const
{
	const APawn* PawnA = Cast<APawn>(ActorA);
	const APawn* PawnB = Cast<APawn>(ActorB);
	const AOEFPlayerState* PSA = PawnA ? PawnA->GetPlayerState<AOEFPlayerState>() : nullptr;
	const AOEFPlayerState* PSB = PawnB ? PawnB->GetPlayerState<AOEFPlayerState>() : nullptr;

	if (!PSA || !PSB)
	{
		return false;
	}

	return PSA->GetTeam() != EOEFTeam::None && PSA->GetTeam() == PSB->GetTeam();
}

void UOEFCombatComponent::FireWeapon()
{
	if (!CanOwnerCombatAct() || !CurrentWeapon || !CurrentWeapon->CanFire())
	{
		return;
	}

	const APawn* OwnerPawn = Cast<APawn>(GetOwner());
	const APlayerController* PC = OwnerPawn ? Cast<APlayerController>(OwnerPawn->GetController()) : nullptr;
	if (!PC)
	{
		return;
	}

	FVector CamLoc;
	FRotator CamRot;
	PC->GetPlayerViewPoint(CamLoc, CamRot);

	if (AOEFPlayerController* OEFPC = Cast<AOEFPlayerController>(const_cast<APlayerController*>(PC)))
	{
		OEFPC->TriggerControllerVibration(EOEFFeedbackEvent::WeaponFire);
	}

	ServerFire(CamLoc, CamRot.Vector());
}

void UOEFCombatComponent::ReloadWeapon()
{
	if (CanOwnerCombatAct() && CurrentWeapon && CurrentWeapon->CanReload())
	{
		if (const APawn* OwnerPawn = Cast<APawn>(GetOwner()))
		{
			if (AOEFPlayerController* OEFPC = Cast<AOEFPlayerController>(OwnerPawn->GetController()))
			{
				OEFPC->TriggerControllerVibration(EOEFFeedbackEvent::Reload);
			}
		}
		ServerReload();
	}
}

void UOEFCombatComponent::SwitchToNextWeapon()
{
	if (CanOwnerCombatAct() && EquippedWeapons.Num() > 1)
	{
		const int32 NextIndex = (CurrentWeaponIndex + 1) % EquippedWeapons.Num();
		ServerSwitchWeapon(NextIndex);
	}
}

void UOEFCombatComponent::SwitchToPreviousWeapon()
{
	if (CanOwnerCombatAct() && EquippedWeapons.Num() > 1)
	{
		const int32 PrevIndex = (CurrentWeaponIndex - 1 + EquippedWeapons.Num()) % EquippedWeapons.Num();
		ServerSwitchWeapon(PrevIndex);
	}
}

void UOEFCombatComponent::ServerFire_Implementation(const FVector_NetQuantize& TraceStart, const FVector_NetQuantizeNormal& ShootDirection)
{
	if (!CanOwnerCombatAct() || !CurrentWeapon || !CurrentWeapon->CanFire())
	{
		return;
	}

	const UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const FOEFWeaponConfig& Config = CurrentWeapon->GetWeaponConfig();
	const double Now = World->GetTimeSeconds();
	if ((Now - LastFireTimeSeconds) < Config.GetTimeBetweenShots() * 0.9)
	{
		return;
	}
	LastFireTimeSeconds = Now;

	CurrentWeapon->ConsumeAmmo();

	const FVector SpreadDir = FMath::VRandCone(FVector(ShootDirection), FMath::DegreesToRadians(Config.SpreadDegrees));
	const FVector TraceEnd = FVector(TraceStart) + (SpreadDir * Config.MaxRange);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(OEFWeaponTrace), true, GetOwner());
	QueryParams.AddIgnoredActor(CurrentWeapon);

	FHitResult HitResult;
	const bool bHit = World->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, QueryParams);

	if (bHit && HitResult.GetActor() && !AreSameTeam(GetOwner(), HitResult.GetActor()))
	{
		float FinalDamage = Config.BaseDamage;
		if (HitResult.BoneName == FName(TEXT("head")))
		{
			FinalDamage *= Config.HeadshotMultiplier;
		}

		APawn* OwnerPawn = Cast<APawn>(GetOwner());
		AController* InstigatorController = OwnerPawn ? OwnerPawn->GetController() : nullptr;
		UGameplayStatics::ApplyPointDamage(
			HitResult.GetActor(),
			FinalDamage,
			SpreadDir,
			HitResult,
			InstigatorController,
			CurrentWeapon,
			UDamageType::StaticClass());
	}

	const FVector ImpactPoint = bHit ? HitResult.ImpactPoint : TraceEnd;
	CurrentWeapon->MulticastPlayFireEffects(ImpactPoint, bHit);
}

void UOEFCombatComponent::ServerReload_Implementation()
{
	if (!CanOwnerCombatAct() || !CurrentWeapon || !CurrentWeapon->CanReload() || !GetWorld())
	{
		return;
	}

	CurrentWeapon->StartReload();
	GetWorld()->GetTimerManager().SetTimer(
		ReloadTimerHandle,
		this,
		&ThisClass::CompleteServerReload,
		CurrentWeapon->GetWeaponConfig().ReloadDuration,
		false);
}

void UOEFCombatComponent::CompleteServerReload()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->CompleteReload();
	}
}

void UOEFCombatComponent::ServerSwitchWeapon_Implementation(int32 NewIndex)
{
	if (CanOwnerCombatAct() && EquippedWeapons.IsValidIndex(NewIndex))
	{
		EquipWeaponAtIndex(NewIndex);
	}
}

void UOEFCombatComponent::OnRep_CurrentWeapon()
{
	for (AOEFWeaponBase* Weapon : EquippedWeapons)
	{
		if (Weapon)
		{
			Weapon->SetActorHiddenInGame(Weapon != CurrentWeapon);
		}
	}

	OnCurrentWeaponChanged.Broadcast(CurrentWeapon);
}
