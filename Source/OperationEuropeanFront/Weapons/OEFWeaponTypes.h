#pragma once

#include "CoreMinimal.h"
#include "OEFWeaponTypes.generated.h"

/**
 * Fictionalized WWII weapon categories.
 */
UENUM(BlueprintType)
enum class EOEFWeaponCategory : uint8
{
	Rifle           UMETA(DisplayName = "Service Rifle"),
	SubmachineGun   UMETA(DisplayName = "Submachine Gun"),
	LightMachineGun UMETA(DisplayName = "Light Machine Gun"),
	Sidearm         UMETA(DisplayName = "Sidearm")
};

/**
 * Data-driven weapon configuration separated from weapon implementation
 * so new fictionalized WWII weapons can be added without modifying combat code.
 */
USTRUCT(BlueprintType)
struct FOEFWeaponConfig
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FText WeaponName = FText::FromString(TEXT("M1943 Service Rifle"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	EOEFWeaponCategory Category = EOEFWeaponCategory::Rifle;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon", meta = (ClampMin = "1.0"))
	float BaseDamage = 34.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon", meta = (ClampMin = "1.0"))
	float HeadshotMultiplier = 2.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon", meta = (ClampMin = "30.0"))
	float FireRateRPM = 320.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon", meta = (ClampMin = "1"))
	int32 MagazineSize = 8;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon", meta = (ClampMin = "0"))
	int32 MaxReserveAmmo = 64;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon", meta = (ClampMin = "0.2"))
	float ReloadDuration = 2.1f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon", meta = (ClampMin = "500.0"))
	float MaxRange = 12000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon", meta = (ClampMin = "0.0"))
	float SpreadDegrees = 1.2f;

	float GetTimeBetweenShots() const
	{
		return (FireRateRPM > 0.0f) ? (60.0f / FireRateRPM) : 0.2f;
	}
};
