#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "OEFInputSettings.generated.h"

UENUM(BlueprintType)
enum class EOEFInputModePreference : uint8
{
	Automatic           UMETA(DisplayName = "Automatic Switching"),
	KeyboardMouseOnly   UMETA(DisplayName = "Keyboard & Mouse"),
	ControllerOnly      UMETA(DisplayName = "Game Controller")
};

UENUM(BlueprintType)
enum class EOEFControllerLayout : uint8
{
	Default     UMETA(DisplayName = "Default"),
	Tactical    UMETA(DisplayName = "Tactical (Swap Crouch/Melee)"),
	Lefty       UMETA(DisplayName = "Left-Handed Sticks")
};

UENUM(BlueprintType)
enum class EOEFFeedbackEvent : uint8
{
	WeaponFire      UMETA(DisplayName = "Weapon Fire"),
	TakeDamage      UMETA(DisplayName = "Take Damage"),
	Explosion       UMETA(DisplayName = "Explosion"),
	Reload          UMETA(DisplayName = "Reload")
};

/**
 * Persistent user preferences for Keyboard/Mouse and Gamepad controls.
 */
USTRUCT(BlueprintType)
struct FOEFControllerSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	EOEFInputModePreference InputMode = EOEFInputModePreference::Automatic;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controller")
	bool bControllerEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controller")
	bool bVibrationEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Controller")
	EOEFControllerLayout ControllerLayout = EOEFControllerLayout::Default;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sensitivity", meta = (ClampMin = "0.1", ClampMax = "5.0"))
	float HorizontalSensitivity = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sensitivity", meta = (ClampMin = "0.1", ClampMax = "5.0"))
	float VerticalSensitivity = 1.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sensitivity", meta = (ClampMin = "0.2", ClampMax = "2.0"))
	float MovementSensitivity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sensitivity", meta = (ClampMin = "0.1", ClampMax = "2.0"))
	float AimSensitivityMultiplier = 0.65f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	bool bInvertYAxis = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Deadzones", meta = (ClampMin = "0.0", ClampMax = "0.5"))
	float LeftStickDeadzone = 0.15f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Deadzones", meta = (ClampMin = "0.0", ClampMax = "0.5"))
	float RightStickDeadzone = 0.15f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Deadzones", meta = (ClampMin = "0.0", ClampMax = "0.5"))
	float TriggerDeadzone = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Assist")
	bool bAimAssistEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Assist", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float AimAssistStrength = 0.35f;
};

/**
 * Local SaveGame container for controller and input preferences.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API UOEFInputSettingsSave : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "OEF|Settings")
	FOEFControllerSettings Settings;

	static const FString SlotName;
	static constexpr int32 UserIndex = 0;

	UFUNCTION(BlueprintCallable, Category = "OEF|Settings")
	static FOEFControllerSettings LoadInputSettings();

	UFUNCTION(BlueprintCallable, Category = "OEF|Settings")
	static bool SaveInputSettings(const FOEFControllerSettings& InSettings);
};
