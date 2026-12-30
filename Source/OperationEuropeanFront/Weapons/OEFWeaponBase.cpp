#include "Weapons/OEFWeaponBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "Net/UnrealNetwork.h"

AOEFWeaponBase::AOEFWeaponBase()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(false);

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	RootComponent = WeaponMesh;
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AOEFWeaponBase::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		CurrentAmmoInMag = WeaponConfig.MagazineSize;
		CurrentReserveAmmo = WeaponConfig.MaxReserveAmmo;
	}
}

void AOEFWeaponBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AOEFWeaponBase, CurrentAmmoInMag);
	DOREPLIFETIME(AOEFWeaponBase, CurrentReserveAmmo);
	DOREPLIFETIME(AOEFWeaponBase, bIsReloading);
}

bool AOEFWeaponBase::CanFire() const
{
	return !bIsReloading && CurrentAmmoInMag > 0;
}

bool AOEFWeaponBase::CanReload() const
{
	return !bIsReloading && CurrentAmmoInMag < WeaponConfig.MagazineSize && CurrentReserveAmmo > 0;
}

void AOEFWeaponBase::ConsumeAmmo()
{
	if (HasAuthority() && CurrentAmmoInMag > 0)
	{
		--CurrentAmmoInMag;
	}
}

void AOEFWeaponBase::StartReload()
{
	if (HasAuthority() && CanReload())
	{
		bIsReloading = true;
	}
}

void AOEFWeaponBase::CompleteReload()
{
	if (!HasAuthority() || !bIsReloading)
	{
		return;
	}

	const int32 Needed = WeaponConfig.MagazineSize - CurrentAmmoInMag;
	const int32 ToLoad = FMath::Min(Needed, CurrentReserveAmmo);
	CurrentAmmoInMag += ToLoad;
	CurrentReserveAmmo -= ToLoad;
	bIsReloading = false;
}

void AOEFWeaponBase::CancelReload()
{
	if (HasAuthority())
	{
		bIsReloading = false;
	}
}

void AOEFWeaponBase::MulticastPlayFireEffects_Implementation(const FVector_NetQuantize& ImpactPoint, bool bDidHit)
{
	BP_OnWeaponFired(ImpactPoint, bDidHit);
}
