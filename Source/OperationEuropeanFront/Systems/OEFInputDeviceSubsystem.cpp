#include "Systems/OEFInputDeviceSubsystem.h"
#include "OperationEuropeanFront.h"
#include "GameFramework/PlayerController.h"
#include "GenericPlatform/GenericPlatformInputDeviceMapper.h"

void UOEFInputDeviceSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	ConnectionChangeHandle = IPlatformInputDeviceMapper::Get().GetOnInputDeviceConnectionChange().AddUObject(
		this, &ThisClass::HandleInputDeviceConnectionChange);

	RefreshConnectedControllers();
}

void UOEFInputDeviceSubsystem::Deinitialize()
{
	IPlatformInputDeviceMapper::Get().GetOnInputDeviceConnectionChange().Remove(ConnectionChangeHandle);
	Super::Deinitialize();
}

void UOEFInputDeviceSubsystem::RefreshConnectedControllers()
{
	TArray<FInputDeviceId> Devices;
	IPlatformInputDeviceMapper::Get().GetAllConnectedInputDevices(Devices);

	int32 GamepadCount = 0;
	for (const FInputDeviceId& DeviceId : Devices)
	{
		const EInputDeviceConnectionState State = IPlatformInputDeviceMapper::Get().GetInputDeviceConnectionState(DeviceId);
		if (State == EInputDeviceConnectionState::Connected)
		{
			++GamepadCount;
		}
	}

	ConnectedControllerCount = GamepadCount;
	if (ConnectedControllerCount == 0 && ActiveInputDevice == EOEFActiveInputDevice::Gamepad)
	{
		ActiveInputDevice = EOEFActiveInputDevice::KeyboardMouse;
		OnActiveInputDeviceChanged.Broadcast(ActiveInputDevice, DetectedBrand);
	}
}

void UOEFInputDeviceSubsystem::HandleInputDeviceConnectionChange(EInputDeviceConnectionState NewState, FPlatformUserId PlatformUserId, FInputDeviceId InputDeviceId)
{
	RefreshConnectedControllers();
	const bool bConnected = (NewState == EInputDeviceConnectionState::Connected);
	UE_LOG(LogOEF, Log, TEXT("Input device %d connection changed: %s (Connected count: %d)"),
		InputDeviceId.GetId(), bConnected ? TEXT("Connected") : TEXT("Disconnected"), ConnectedControllerCount);
	OnControllerConnectionChanged.Broadcast(bConnected, ConnectedControllerCount);
}

void UOEFInputDeviceSubsystem::NotifyInputKeyPressed(const FKey& Key, const FOEFControllerSettings& Settings)
{
	if (!Key.IsValid())
	{
		return;
	}

	if (Settings.InputMode == EOEFInputModePreference::KeyboardMouseOnly)
	{
		if (ActiveInputDevice != EOEFActiveInputDevice::KeyboardMouse)
		{
			ActiveInputDevice = EOEFActiveInputDevice::KeyboardMouse;
			OnActiveInputDeviceChanged.Broadcast(ActiveInputDevice, DetectedBrand);
		}
		return;
	}

	if (Settings.InputMode == EOEFInputModePreference::ControllerOnly && Settings.bControllerEnabled)
	{
		if (ActiveInputDevice != EOEFActiveInputDevice::Gamepad)
		{
			ActiveInputDevice = EOEFActiveInputDevice::Gamepad;
			OnActiveInputDeviceChanged.Broadcast(ActiveInputDevice, DetectedBrand);
		}
		return;
	}

	const bool bIsGamepad = Key.IsGamepadKey();
	if (bIsGamepad && !Settings.bControllerEnabled)
	{
		return;
	}

	const EOEFActiveInputDevice NewDevice = bIsGamepad ? EOEFActiveInputDevice::Gamepad : EOEFActiveInputDevice::KeyboardMouse;
	if (NewDevice != ActiveInputDevice)
	{
		ActiveInputDevice = NewDevice;
		OnActiveInputDeviceChanged.Broadcast(ActiveInputDevice, DetectedBrand);
	}
}

void UOEFInputDeviceSubsystem::PlayVibrationFeedback(APlayerController* PC, EOEFFeedbackEvent EventType, const FOEFControllerSettings& Settings)
{
	if (!PC || !Settings.bControllerEnabled || !Settings.bVibrationEnabled || ActiveInputDevice != EOEFActiveInputDevice::Gamepad)
	{
		return;
	}

	float Intensity = 0.0f;
	float Duration = 0.0f;
	bool bLargeMotor = false;
	bool bSmallMotor = true;

	switch (EventType)
	{
	case EOEFFeedbackEvent::WeaponFire:
		Intensity = 0.45f;
		Duration = 0.08f;
		bLargeMotor = true;
		bSmallMotor = true;
		break;
	case EOEFFeedbackEvent::TakeDamage:
		Intensity = 0.70f;
		Duration = 0.18f;
		bLargeMotor = true;
		bSmallMotor = false;
		break;
	case EOEFFeedbackEvent::Explosion:
		Intensity = 0.95f;
		Duration = 0.35f;
		bLargeMotor = true;
		bSmallMotor = true;
		break;
	case EOEFFeedbackEvent::Reload:
		Intensity = 0.25f;
		Duration = 0.06f;
		bLargeMotor = false;
		bSmallMotor = true;
		break;
	}

	PC->PlayDynamicForceFeedback(Intensity, Duration, bLargeMotor, bLargeMotor, bSmallMotor, bSmallMotor);
}
