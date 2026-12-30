#include "Characters/OEFPlayerController.h"
#include "GameModes/OEFLobbyGameMode.h"
#include "Systems/OEFInputDeviceSubsystem.h"
#include "Teams/OEFPlayerState.h"
#include "OperationEuropeanFront.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"

AOEFPlayerController::AOEFPlayerController()
{
}

void AOEFPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		ControllerSettings = UOEFInputSettingsSave::LoadInputSettings();
		LookSensitivity = ControllerSettings.HorizontalSensitivity;
		GamepadLookSensitivity = ControllerSettings.HorizontalSensitivity;
		bInvertLookY = ControllerSettings.bInvertYAxis;

		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

bool AOEFPlayerController::InputKey(const FInputKeyParams& Params)
{
	if (IsLocalController())
	{
		if (Params.Key.IsGamepadKey() && !ControllerSettings.bControllerEnabled)
		{
			return false;
		}

		if (UOEFInputDeviceSubsystem* InputSys = ULocalPlayer::GetSubsystem<UOEFInputDeviceSubsystem>(GetLocalPlayer()))
		{
			InputSys->NotifyInputKeyPressed(Params.Key, ControllerSettings);
		}
	}

	return Super::InputKey(Params);
}

void AOEFPlayerController::ApplyAndSaveControllerSettings(const FOEFControllerSettings& NewSettings)
{
	ControllerSettings = NewSettings;
	LookSensitivity = NewSettings.HorizontalSensitivity;
	GamepadLookSensitivity = NewSettings.HorizontalSensitivity;
	bInvertLookY = NewSettings.bInvertYAxis;
	UOEFInputSettingsSave::SaveInputSettings(ControllerSettings);
}

void AOEFPlayerController::TriggerControllerVibration(EOEFFeedbackEvent EventType)
{
	if (IsLocalController())
	{
		if (UOEFInputDeviceSubsystem* InputSys = ULocalPlayer::GetSubsystem<UOEFInputDeviceSubsystem>(GetLocalPlayer()))
		{
			InputSys->PlayVibrationFeedback(this, EventType, ControllerSettings);
		}
	}
}

void AOEFPlayerController::SetLookSensitivity(float NewSensitivity)
{
	LookSensitivity = FMath::Clamp(NewSensitivity, 0.1f, 5.0f);
}

void AOEFPlayerController::SetGamepadLookSensitivity(float NewSensitivity)
{
	GamepadLookSensitivity = FMath::Clamp(NewSensitivity, 0.1f, 5.0f);
}

void AOEFPlayerController::SetInvertLookY(bool bNewInvert)
{
	bInvertLookY = bNewInvert;
}

void AOEFPlayerController::ServerSetReadyStatus_Implementation(bool bNewReady)
{
	if (AOEFLobbyGameMode* LobbyGM = GetWorld() ? GetWorld()->GetAuthGameMode<AOEFLobbyGameMode>() : nullptr)
	{
		LobbyGM->HandleSetPlayerReady(this, bNewReady);
	}
	else if (AOEFPlayerState* PS = GetPlayerState<AOEFPlayerState>())
	{
		PS->SetReady(bNewReady);
	}
}

void AOEFPlayerController::ServerRequestTeamSwitch_Implementation(EOEFTeam RequestedTeam)
{
	if (AOEFLobbyGameMode* LobbyGM = GetWorld() ? GetWorld()->GetAuthGameMode<AOEFLobbyGameMode>() : nullptr)
	{
		LobbyGM->HandleRequestTeamSwitch(this, RequestedTeam);
	}
}

void AOEFPlayerController::ServerHostUpdateLobbySettings_Implementation(const FOEFHostSettings& NewSettings)
{
	if (AOEFLobbyGameMode* LobbyGM = GetWorld() ? GetWorld()->GetAuthGameMode<AOEFLobbyGameMode>() : nullptr)
	{
		LobbyGM->HandleHostUpdateSettings(this, NewSettings);
	}
}

void AOEFPlayerController::ServerHostStartMatch_Implementation()
{
	if (AOEFLobbyGameMode* LobbyGM = GetWorld() ? GetWorld()->GetAuthGameMode<AOEFLobbyGameMode>() : nullptr)
	{
		LobbyGM->HandleHostStartMatch(this);
	}
}

void AOEFPlayerController::ClientReceiveStatusMessage_Implementation(const FString& Message)
{
	UE_LOG(LogOEFNet, Log, TEXT("[Server Status] %s"), *Message);
	OnStatusMessageReceived.Broadcast(Message);
}
