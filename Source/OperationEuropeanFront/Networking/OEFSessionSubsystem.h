#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "OnlineSessionSettings.h"
#include "Teams/OEFTypes.h"
#include "OEFSessionSubsystem.generated.h"

class UNetDriver;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOEFOnCreateSessionComplete, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOEFOnFindSessionsComplete, bool, bWasSuccessful, const TArray<FOEFSessionResult>&, Results);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOEFOnJoinSessionComplete, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOEFOnDestroySessionComplete, bool, bWasSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOEFOnConnectionStatusChanged, EOEFConnectionState, NewState, const FString&, StatusMessage);

/**
 * Manages LAN multiplayer sessions via OnlineSubsystemNull and direct IP travel.
 * Handles session creation, discovery, joining, destruction, IP validation,
 * connection timeouts, and network error recovery without internet access.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API UOEFSessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "OEF|Networking")
	void HostLANSession(const FOEFHostSettings& HostSettings);

	UFUNCTION(BlueprintCallable, Category = "OEF|Networking")
	void FindLANSessions(int32 MaxSearchResults = 50);

	UFUNCTION(BlueprintCallable, Category = "OEF|Networking")
	void JoinLANSessionByIndex(int32 SearchResultIndex);

	UFUNCTION(BlueprintCallable, Category = "OEF|Networking")
	void JoinByIPAddress(const FString& IPAddress, int32 Port = 7777);

	UFUNCTION(BlueprintCallable, Category = "OEF|Networking")
	void DestroyCurrentSession();

	UFUNCTION(BlueprintCallable, Category = "OEF|Networking")
	void LeaveSessionAndReturnToMenu();

	UFUNCTION(BlueprintCallable, Category = "OEF|Networking")
	void UpdateSessionSettings(const FOEFHostSettings& UpdatedSettings);

	UFUNCTION(BlueprintPure, Category = "OEF|Networking")
	EOEFConnectionState GetConnectionState() const { return ConnectionState; }

	UFUNCTION(BlueprintPure, Category = "OEF|Networking")
	FString GetLastStatusMessage() const { return LastStatusMessage; }

	UFUNCTION(BlueprintPure, Category = "OEF|Networking")
	const FOEFHostSettings& GetActiveHostSettings() const { return ActiveHostSettings; }

	UFUNCTION(BlueprintPure, Category = "OEF|Networking")
	static bool IsValidIPv4Address(const FString& IPAddress);

	UFUNCTION(BlueprintCallable, Category = "OEF|Networking")
	TArray<FOEFSessionResult> GetActiveDiscoveredSessions();

	UFUNCTION(BlueprintPure, Category = "OEF|Networking")
	static FString GetLocalGameVersion();

	UPROPERTY(BlueprintAssignable, Category = "OEF|Networking")
	FOEFOnCreateSessionComplete OnCreateSessionComplete;

	UPROPERTY(BlueprintAssignable, Category = "OEF|Networking")
	FOEFOnFindSessionsComplete OnFindSessionsComplete;

	UPROPERTY(BlueprintAssignable, Category = "OEF|Networking")
	FOEFOnJoinSessionComplete OnJoinSessionComplete;

	UPROPERTY(BlueprintAssignable, Category = "OEF|Networking")
	FOEFOnDestroySessionComplete OnDestroySessionComplete;

	UPROPERTY(BlueprintAssignable, Category = "OEF|Networking")
	FOEFOnConnectionStatusChanged OnConnectionStatusChanged;

protected:
	void HandleCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	void HandleFindSessionsComplete(bool bWasSuccessful);
	void HandleJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	void HandleDestroySessionComplete(FName SessionName, bool bWasSuccessful);

	void HandleNetworkFailure(UWorld* World, UNetDriver* NetDriver, ENetworkFailure::Type FailureType, const FString& ErrorString);
	void HandleTravelFailure(UWorld* World, ETravelFailure::Type FailureType, const FString& ErrorString);
	void HandleConnectionTimeout();

	void CreateSessionInternal();
	void SetConnectionStatus(EOEFConnectionState NewState, const FString& Message);
	void ClearConnectionTimeout();

	UPROPERTY(EditDefaultsOnly, Category = "OEF|Networking")
	FName LobbyMapName = FName(TEXT("/Game/Maps/L_Lobby"));

	UPROPERTY(EditDefaultsOnly, Category = "OEF|Networking")
	FName MainMenuMapName = FName(TEXT("/Game/Maps/L_MainMenu"));

	UPROPERTY(EditDefaultsOnly, Category = "OEF|Networking")
	float DirectConnectTimeoutSeconds = 15.0f;

	UPROPERTY(EditDefaultsOnly, Category = "OEF|Networking")
	double SessionExpirationSeconds = 15.0;

private:
	IOnlineSessionPtr GetSessionInterface() const;

	TSharedPtr<FOnlineSessionSearch> LastSessionSearch;
	TArray<FOEFSessionResult> CachedDiscoveredSessions;
	FOEFHostSettings PendingHostSettings;
	FOEFHostSettings ActiveHostSettings;

	EOEFConnectionState ConnectionState = EOEFConnectionState::Idle;
	FString LastStatusMessage;

	bool bCreateSessionOnDestroy = false;
	bool bReturnToMenuOnDestroy = false;

	FTimerHandle ConnectionTimeoutHandle;

	FDelegateHandle CreateSessionCompleteHandle;
	FDelegateHandle FindSessionsCompleteHandle;
	FDelegateHandle JoinSessionCompleteHandle;
	FDelegateHandle DestroySessionCompleteHandle;
	FDelegateHandle NetworkFailureHandle;
	FDelegateHandle TravelFailureHandle;
};
