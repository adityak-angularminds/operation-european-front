#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Systems/OEFInputSettings.h"
#include "Teams/OEFTypes.h"
#include "OEFPlayerController.generated.h"

class UInputMappingContext;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOEFOnStatusMessageReceived, const FString&, Message);

/**
 * Base PlayerController for Operation: European Front.
 * Manages EnhancedInput mapping context, sensitivity preferences, and lobby/match RPCs.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AOEFPlayerController();

	virtual bool InputKey(const FInputKeyParams& Params) override;

	UFUNCTION(BlueprintCallable, Category = "OEF|Settings")
	const FOEFControllerSettings& GetControllerSettings() const { return ControllerSettings; }

	UFUNCTION(BlueprintCallable, Category = "OEF|Settings")
	void ApplyAndSaveControllerSettings(const FOEFControllerSettings& NewSettings);

	UFUNCTION(BlueprintCallable, Category = "OEF|Input")
	void TriggerControllerVibration(EOEFFeedbackEvent EventType);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "OEF|Lobby")
	void ServerSetReadyStatus(bool bNewReady);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "OEF|Lobby")
	void ServerRequestTeamSwitch(EOEFTeam RequestedTeam);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "OEF|Lobby")
	void ServerHostUpdateLobbySettings(const FOEFHostSettings& NewSettings);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category = "OEF|Lobby")
	void ServerHostStartMatch();

	UFUNCTION(Client, Reliable)
	void ClientReceiveStatusMessage(const FString& Message);

	UFUNCTION(BlueprintPure, Category = "OEF|Controls")
	float GetLookSensitivity() const { return LookSensitivity; }

	UFUNCTION(BlueprintCallable, Category = "OEF|Controls")
	void SetLookSensitivity(float NewSensitivity);

	UFUNCTION(BlueprintPure, Category = "OEF|Controls")
	float GetGamepadLookSensitivity() const { return GamepadLookSensitivity; }

	UFUNCTION(BlueprintCallable, Category = "OEF|Controls")
	void SetGamepadLookSensitivity(float NewSensitivity);

	UFUNCTION(BlueprintPure, Category = "OEF|Controls")
	bool IsInvertLookY() const { return bInvertLookY; }

	UFUNCTION(BlueprintCallable, Category = "OEF|Controls")
	void SetInvertLookY(bool bNewInvert);

	UPROPERTY(BlueprintAssignable, Category = "OEF|Networking")
	FOEFOnStatusMessageReceived OnStatusMessageReceived;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "OEF|Controls", meta = (ClampMin = "0.1", ClampMax = "5.0"))
	float LookSensitivity = 1.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "OEF|Controls", meta = (ClampMin = "0.1", ClampMax = "5.0"))
	float GamepadLookSensitivity = 1.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintWriteWrite, Category = "OEF|Controls")
	bool bInvertLookY = false;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Settings")
	FOEFControllerSettings ControllerSettings;
};
