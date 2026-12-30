#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "InputCoreTypes.h"
#include "Systems/OEFInputSettings.h"
#include "OEFInputDeviceSubsystem.generated.h"

class APlayerController;

UENUM(BlueprintType)
enum class EOEFActiveInputDevice : uint8
{
	KeyboardMouse   UMETA(DisplayName = "Keyboard & Mouse"),
	Gamepad         UMETA(DisplayName = "Game Controller")
};

UENUM(BlueprintType)
enum class EOEFControllerBrand : uint8
{
	UnknownGeneric  UMETA(DisplayName = "Generic Controller"),
	Xbox            UMETA(DisplayName = "Xbox"),
	PlayStation     UMETA(DisplayName = "PlayStation"),
	SteamDeck       UMETA(DisplayName = "Steam Deck")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOEFOnActiveInputDeviceChanged, EOEFActiveInputDevice, NewDevice, EOEFControllerBrand, ControllerBrand);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOEFOnControllerConnectionChanged, bool, bConnected, int32, ConnectedCount);

/**
 * Tracks active input device (Keyboard/Mouse vs Gamepad), controller connect/disconnect,
 * brand identification (with generic fallback), and vibration feedback.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API UOEFInputDeviceSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	void NotifyInputKeyPressed(const FKey& Key, const FOEFControllerSettings& Settings);
	void PlayVibrationFeedback(APlayerController* PC, EOEFFeedbackEvent EventType, const FOEFControllerSettings& Settings);

	UFUNCTION(BlueprintPure, Category = "OEF|Input")
	EOEFActiveInputDevice GetActiveInputDevice() const { return ActiveInputDevice; }

	UFUNCTION(BlueprintPure, Category = "OEF|Input")
	EOEFControllerBrand GetControllerBrand() const { return DetectedBrand; }

	UFUNCTION(BlueprintPure, Category = "OEF|Input")
	bool IsControllerConnected() const { return ConnectedControllerCount > 0; }

	UFUNCTION(BlueprintPure, Category = "OEF|Input")
	int32 GetConnectedControllerCount() const { return ConnectedControllerCount; }

	UPROPERTY(BlueprintAssignable, Category = "OEF|Input")
	FOEFOnActiveInputDeviceChanged OnActiveInputDeviceChanged;

	UPROPERTY(BlueprintAssignable, Category = "OEF|Input")
	FOEFOnControllerConnectionChanged OnControllerConnectionChanged;

protected:
	void HandleInputDeviceConnectionChange(EInputDeviceConnectionState NewState, FPlatformUserId PlatformUserId, FInputDeviceId InputDeviceId);
	void RefreshConnectedControllers();

private:
	EOEFActiveInputDevice ActiveInputDevice = EOEFActiveInputDevice::KeyboardMouse;
	EOEFControllerBrand DetectedBrand = EOEFControllerBrand::UnknownGeneric;
	int32 ConnectedControllerCount = 0;

	FDelegateHandle ConnectionChangeHandle;
};
