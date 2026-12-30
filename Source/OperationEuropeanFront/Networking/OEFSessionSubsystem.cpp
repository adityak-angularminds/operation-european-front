#include "Networking/OEFSessionSubsystem.h"
#include "Networking/OEFVersionInfo.h"
#include "OperationEuropeanFront.h"
#include "Engine/Engine.h"
#include "HAL/PlatformTime.h"
#include "OnlineSubsystem.h"
#include "Online/OnlineSessionNames.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

namespace OEFSessionKeys
{
	const FName ServerName(TEXT("OEF_SERVER_NAME"));
	const FName MapName(TEXT("OEF_MAP_NAME"));
	const FName GameModeName(TEXT("OEF_GAMEMODE"));
	const FName MatchDuration(TEXT("OEF_DURATION"));
	const FName HostPlatform(TEXT("OEF_HOST_PLATFORM"));
	const FName GameVersion(TEXT("OEF_GAME_VERSION"));
	const FName ProtocolVersion(TEXT("OEF_PROTOCOL_VERSION"));
	const FName ContentVersion(TEXT("OEF_CONTENT_VERSION"));
}

void UOEFSessionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	if (IOnlineSessionPtr SessionInterface = GetSessionInterface())
	{
		CreateSessionCompleteHandle = SessionInterface->AddOnCreateSessionCompleteDelegate_Handle(
			FOnCreateSessionCompleteDelegate::CreateUObject(this, &ThisClass::HandleCreateSessionComplete));
		FindSessionsCompleteHandle = SessionInterface->AddOnFindSessionsCompleteDelegate_Handle(
			FOnFindSessionsCompleteDelegate::CreateUObject(this, &ThisClass::HandleFindSessionsComplete));
		JoinSessionCompleteHandle = SessionInterface->AddOnJoinSessionCompleteDelegate_Handle(
			FOnJoinSessionCompleteDelegate::CreateUObject(this, &ThisClass::HandleJoinSessionComplete));
		DestroySessionCompleteHandle = SessionInterface->AddOnDestroySessionCompleteDelegate_Handle(
			FOnDestroySessionCompleteDelegate::CreateUObject(this, &ThisClass::HandleDestroySessionComplete));
	}
	else
	{
		UE_LOG(LogOEFNet, Error, TEXT("OnlineSession interface unavailable during subsystem initialization."));
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("LAN networking subsystem unavailable."));
	}

	if (GEngine)
	{
		NetworkFailureHandle = GEngine->OnNetworkFailure().AddUObject(this, &ThisClass::HandleNetworkFailure);
		TravelFailureHandle = GEngine->OnTravelFailure().AddUObject(this, &ThisClass::HandleTravelFailure);
	}
}

void UOEFSessionSubsystem::Deinitialize()
{
	ClearConnectionTimeout();

	if (IOnlineSessionPtr SessionInterface = GetSessionInterface())
	{
		SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateSessionCompleteHandle);
		SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionsCompleteHandle);
		SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionCompleteHandle);
		SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(DestroySessionCompleteHandle);
	}

	if (GEngine)
	{
		GEngine->OnNetworkFailure().Remove(NetworkFailureHandle);
		GEngine->OnTravelFailure().Remove(TravelFailureHandle);
	}

	Super::Deinitialize();
}

IOnlineSessionPtr UOEFSessionSubsystem::GetSessionInterface() const
{
	if (IOnlineSubsystem* Subsystem = IOnlineSubsystem::Get())
	{
		return Subsystem->GetSessionInterface();
	}
	return nullptr;
}

void UOEFSessionSubsystem::SetConnectionStatus(EOEFConnectionState NewState, const FString& Message)
{
	ConnectionState = NewState;
	LastStatusMessage = Message;
	UE_LOG(LogOEFNet, Log, TEXT("[NetStatus %d] %s"), static_cast<int32>(NewState), *Message);
	OnConnectionStatusChanged.Broadcast(NewState, Message);
}

void UOEFSessionSubsystem::ClearConnectionTimeout()
{
	if (const UGameInstance* GI = GetGameInstance())
	{
		if (UWorld* World = GI->GetWorld())
		{
			World->GetTimerManager().ClearTimer(ConnectionTimeoutHandle);
		}
	}
}

void UOEFSessionSubsystem::HostLANSession(const FOEFHostSettings& HostSettings)
{
	IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (!SessionInterface.IsValid())
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Cannot host: OnlineSession interface is unavailable."));
		OnCreateSessionComplete.Broadcast(false);
		return;
	}

	PendingHostSettings = HostSettings;
	PendingHostSettings.MaxPlayers = FMath::Clamp(PendingHostSettings.MaxPlayers, 2, 16);
	bReturnToMenuOnDestroy = false;

	SetConnectionStatus(EOEFConnectionState::CreatingSession, TEXT("Creating LAN session..."));

	// Destroy any existing session asynchronously before creating the new one.
	if (SessionInterface->GetNamedSession(NAME_GameSession) != nullptr)
	{
		bCreateSessionOnDestroy = true;
		SessionInterface->DestroySession(NAME_GameSession);
		return;
	}

	CreateSessionInternal();
}

void UOEFSessionSubsystem::CreateSessionInternal()
{
	IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (!SessionInterface.IsValid())
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Session interface lost during creation."));
		OnCreateSessionComplete.Broadcast(false);
		return;
	}

	FOnlineSessionSettings Settings;
	Settings.bIsLANMatch = true;
	Settings.bUsesPresence = false;
	Settings.bAllowJoinInProgress = true;
	Settings.bShouldAdvertise = true;
	Settings.bAllowJoinViaPresence = false;
	Settings.NumPublicConnections = PendingHostSettings.MaxPlayers;

	Settings.Set(OEFSessionKeys::ServerName, PendingHostSettings.ServerName, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	Settings.Set(OEFSessionKeys::MapName, PendingHostSettings.MapName, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	Settings.Set(OEFSessionKeys::GameModeName, UEnum::GetValueAsString(PendingHostSettings.GameMode), EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	Settings.Set(OEFSessionKeys::MatchDuration, PendingHostSettings.MatchDurationSeconds, EOnlineDataAdvertisementType::ViaOnlineService);
	Settings.Set(OEFSessionKeys::HostPlatform, UGameplayStatics::GetPlatformName(), EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	Settings.Set(OEFSessionKeys::GameVersion, OEFVersion::GameVersion, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	Settings.Set(OEFSessionKeys::ProtocolVersion, OEFVersion::ProtocolVersion, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	Settings.Set(OEFSessionKeys::ContentVersion, OEFVersion::ContentVersion, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);

	const ULocalPlayer* LocalPlayer = GetGameInstance() ? GetGameInstance()->GetFirstGamePlayer() : nullptr;
	const FUniqueNetIdRepl NetId = LocalPlayer ? LocalPlayer->GetPreferredUniqueNetId() : FUniqueNetIdRepl();

	const bool bStarted = NetId.IsValid()
		? SessionInterface->CreateSession(*NetId, NAME_GameSession, Settings)
		: SessionInterface->CreateSession(0, NAME_GameSession, Settings);

	if (!bStarted)
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Failed to start LAN session creation."));
		OnCreateSessionComplete.Broadcast(false);
	}
}

void UOEFSessionSubsystem::FindLANSessions(int32 MaxSearchResults)
{
	IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (!SessionInterface.IsValid())
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Cannot search: OnlineSession interface unavailable."));
		OnFindSessionsComplete.Broadcast(false, {});
		return;
	}

	SetConnectionStatus(EOEFConnectionState::SearchingSessions, TEXT("Searching local network for LAN games..."));

	LastSessionSearch = MakeShared<FOnlineSessionSearch>();
	LastSessionSearch->bIsLanQuery = true;
	LastSessionSearch->MaxSearchResults = FMath::Clamp(MaxSearchResults, 1, 100);
	LastSessionSearch->TimeoutInSeconds = 5.0f;

	const ULocalPlayer* LocalPlayer = GetGameInstance() ? GetGameInstance()->GetFirstGamePlayer() : nullptr;
	const FUniqueNetIdRepl NetId = LocalPlayer ? LocalPlayer->GetPreferredUniqueNetId() : FUniqueNetIdRepl();

	const bool bStarted = NetId.IsValid()
		? SessionInterface->FindSessions(*NetId, LastSessionSearch.ToSharedRef())
		: SessionInterface->FindSessions(0, LastSessionSearch.ToSharedRef());

	if (!bStarted)
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Failed to start LAN session discovery."));
		OnFindSessionsComplete.Broadcast(false, {});
	}
}

void UOEFSessionSubsystem::JoinLANSessionByIndex(int32 SearchResultIndex)
{
	IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (!SessionInterface.IsValid() || !LastSessionSearch.IsValid() || !LastSessionSearch->SearchResults.IsValidIndex(SearchResultIndex))
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Selected LAN session is no longer valid."));
		OnJoinSessionComplete.Broadcast(false);
		return;
	}

	if (CachedDiscoveredSessions.IsValidIndex(SearchResultIndex) && !CachedDiscoveredSessions[SearchResultIndex].bIsVersionCompatible)
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Your game version is incompatible with this server."));
		OnJoinSessionComplete.Broadcast(false);
		return;
	}

	SetConnectionStatus(EOEFConnectionState::JoiningSession, TEXT("Joining LAN session..."));

	const ULocalPlayer* LocalPlayer = GetGameInstance() ? GetGameInstance()->GetFirstGamePlayer() : nullptr;
	const FUniqueNetIdRepl NetId = LocalPlayer ? LocalPlayer->GetPreferredUniqueNetId() : FUniqueNetIdRepl();

	const FOnlineSessionSearchResult& ChosenResult = LastSessionSearch->SearchResults[SearchResultIndex];
	const bool bStarted = NetId.IsValid()
		? SessionInterface->JoinSession(*NetId, NAME_GameSession, ChosenResult)
		: SessionInterface->JoinSession(0, NAME_GameSession, ChosenResult);

	if (!bStarted)
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Failed to initiate LAN session join."));
		OnJoinSessionComplete.Broadcast(false);
	}
}

bool UOEFSessionSubsystem::IsValidIPv4Address(const FString& IPAddress)
{
	const FString Trimmed = IPAddress.TrimStartAndEnd();
	if (Trimmed.Equals(TEXT("localhost"), ESearchCase::IgnoreCase))
	{
		return true;
	}

	TArray<FString> Octets;
	Trimmed.ParseIntoArray(Octets, TEXT("."), false);
	if (Octets.Num() != 4)
	{
		return false;
	}

	for (const FString& Octet : Octets)
	{
		if (Octet.IsEmpty() || !Octet.IsNumeric())
		{
			return false;
		}
		const int32 Value = FCString::Atoi(*Octet);
		if (Value < 0 || Value > 255)
		{
			return false;
		}
	}

	return true;
}

void UOEFSessionSubsystem::JoinByIPAddress(const FString& IPAddress, int32 Port)
{
	const FString TrimmedIP = IPAddress.TrimStartAndEnd();
	if (!IsValidIPv4Address(TrimmedIP))
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Invalid IPv4 address. Expected format: 192.168.1.10"));
		return;
	}

	if (Port < 1 || Port > 65535)
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Invalid port number. Must be between 1 and 65535."));
		return;
	}

	APlayerController* PC = GetGameInstance() ? GetGameInstance()->GetFirstLocalPlayerController() : nullptr;
	if (!PC)
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Local PlayerController unavailable for IP connection."));
		return;
	}

	const FString TargetURL = FString::Printf(
		TEXT("%s:%d?proto=%d&content=%d&ver=%s"),
		*TrimmedIP,
		Port,
		OEFVersion::ProtocolVersion,
		OEFVersion::ContentVersion,
		*OEFVersion::GameVersion);
	SetConnectionStatus(EOEFConnectionState::ConnectingByIP, FString::Printf(TEXT("Connecting to %s:%d..."), *TrimmedIP, Port));

	if (UWorld* World = GetGameInstance()->GetWorld())
	{
		World->GetTimerManager().SetTimer(
			ConnectionTimeoutHandle,
			this,
			&ThisClass::HandleConnectionTimeout,
			DirectConnectTimeoutSeconds,
			false);
	}

	PC->ClientTravel(TargetURL, ETravelType::TRAVEL_Absolute);
}

void UOEFSessionSubsystem::DestroyCurrentSession()
{
	ClearConnectionTimeout();

	if (IOnlineSessionPtr SessionInterface = GetSessionInterface())
	{
		if (SessionInterface->GetNamedSession(NAME_GameSession) != nullptr)
		{
			SetConnectionStatus(EOEFConnectionState::Disconnecting, TEXT("Closing LAN session..."));
			SessionInterface->DestroySession(NAME_GameSession);
			return;
		}
	}

	SetConnectionStatus(EOEFConnectionState::Idle, TEXT("Disconnected."));
	OnDestroySessionComplete.Broadcast(true);
}

void UOEFSessionSubsystem::LeaveSessionAndReturnToMenu()
{
	bReturnToMenuOnDestroy = true;
	DestroyCurrentSession();

	if (IOnlineSessionPtr SessionInterface = GetSessionInterface())
	{
		if (SessionInterface->GetNamedSession(NAME_GameSession) == nullptr)
		{
			bReturnToMenuOnDestroy = false;
			if (const UGameInstance* GI = GetGameInstance())
			{
				UGameplayStatics::OpenLevel(GI->GetWorld(), MainMenuMapName);
			}
		}
	}
}

void UOEFSessionSubsystem::UpdateSessionSettings(const FOEFHostSettings& UpdatedSettings)
{
	ActiveHostSettings = UpdatedSettings;
	IOnlineSessionPtr SessionInterface = GetSessionInterface();
	if (!SessionInterface.IsValid())
	{
		return;
	}

	if (FOnlineSessionSettings* CurrentSettings = SessionInterface->GetSessionSettings(NAME_GameSession))
	{
		CurrentSettings->NumPublicConnections = FMath::Clamp(UpdatedSettings.MaxPlayers, 2, 16);
		CurrentSettings->Set(OEFSessionKeys::ServerName, UpdatedSettings.ServerName, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
		CurrentSettings->Set(OEFSessionKeys::MapName, UpdatedSettings.MapName, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
		CurrentSettings->Set(OEFSessionKeys::GameModeName, UEnum::GetValueAsString(UpdatedSettings.GameMode), EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
		CurrentSettings->Set(OEFSessionKeys::MatchDuration, UpdatedSettings.MatchDurationSeconds, EOnlineDataAdvertisementType::ViaOnlineService);
		SessionInterface->UpdateSession(NAME_GameSession, *CurrentSettings, true);
	}
}

void UOEFSessionSubsystem::HandleCreateSessionComplete(FName SessionName, bool bWasSuccessful)
{
	if (bWasSuccessful)
	{
		ActiveHostSettings = PendingHostSettings;
		SetConnectionStatus(EOEFConnectionState::Hosting, FString::Printf(TEXT("Hosting '%s' — opening lobby..."), *ActiveHostSettings.ServerName));
		OnCreateSessionComplete.Broadcast(true);

		if (const UGameInstance* GI = GetGameInstance())
		{
			UGameplayStatics::OpenLevel(GI->GetWorld(), LobbyMapName, true, TEXT("listen"));
		}
	}
	else
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("Failed to create LAN session."));
		OnCreateSessionComplete.Broadcast(false);
	}
}

void UOEFSessionSubsystem::HandleFindSessionsComplete(bool bWasSuccessful)
{
	TArray<FOEFSessionResult> ParsedResults;
	const double NowSeconds = FPlatformTime::Seconds();

	if (bWasSuccessful && LastSessionSearch.IsValid())
	{
		for (int32 Index = 0; Index < LastSessionSearch->SearchResults.Num(); ++Index)
		{
			const FOnlineSessionSearchResult& Raw = LastSessionSearch->SearchResults[Index];
			FOEFSessionResult Entry;
			Entry.SearchResultIndex = Index;
			Entry.HostName = Raw.Session.OwningUserName;
			Entry.MaxPlayers = Raw.Session.SessionSettings.NumPublicConnections;
			Entry.CurrentPlayers = Entry.MaxPlayers - Raw.Session.NumOpenPublicConnections;
			Entry.PingMs = Raw.PingInMs;
			Entry.LastSeenTimeSeconds = NowSeconds;

			Raw.Session.SessionSettings.Get(OEFSessionKeys::ServerName, Entry.ServerName);
			Raw.Session.SessionSettings.Get(OEFSessionKeys::MapName, Entry.MapName);
			Raw.Session.SessionSettings.Get(OEFSessionKeys::GameModeName, Entry.GameModeName);
			Raw.Session.SessionSettings.Get(OEFSessionKeys::HostPlatform, Entry.HostPlatform);
			Raw.Session.SessionSettings.Get(OEFSessionKeys::GameVersion, Entry.GameVersion);
			Raw.Session.SessionSettings.Get(OEFSessionKeys::ProtocolVersion, Entry.ProtocolVersion);
			Raw.Session.SessionSettings.Get(OEFSessionKeys::ContentVersion, Entry.ContentVersion);

			Entry.bIsVersionCompatible = OEFVersion::IsCompatible(Entry.ProtocolVersion, Entry.ContentVersion);

			ParsedResults.Add(Entry);
		}

		CachedDiscoveredSessions = ParsedResults;
		SetConnectionStatus(EOEFConnectionState::Idle, FString::Printf(TEXT("Found %d LAN session(s)."), ParsedResults.Num()));
	}
	else
	{
		SetConnectionStatus(EOEFConnectionState::Error, TEXT("LAN session search failed or timed out."));
	}

	OnFindSessionsComplete.Broadcast(bWasSuccessful, ParsedResults);
}

TArray<FOEFSessionResult> UOEFSessionSubsystem::GetActiveDiscoveredSessions()
{
	const double NowSeconds = FPlatformTime::Seconds();
	CachedDiscoveredSessions.RemoveAll([NowSeconds, this](const FOEFSessionResult& Entry)
	{
		return (NowSeconds - Entry.LastSeenTimeSeconds) > SessionExpirationSeconds;
	});
	return CachedDiscoveredSessions;
}

FString UOEFSessionSubsystem::GetLocalGameVersion()
{
	return OEFVersion::GameVersion;
}

void UOEFSessionSubsystem::HandleJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	const bool bSuccess = (Result == EOnJoinSessionCompleteResult::Success);
	if (bSuccess)
	{
		if (IOnlineSessionPtr SessionInterface = GetSessionInterface())
		{
			FString ConnectInfo;
			if (SessionInterface->GetResolvedConnectString(SessionName, ConnectInfo))
			{
				if (APlayerController* PC = GetGameInstance() ? GetGameInstance()->GetFirstLocalPlayerController() : nullptr)
				{
					SetConnectionStatus(EOEFConnectionState::Connected, FString::Printf(TEXT("Joined session — travelling to %s..."), *ConnectInfo));
					PC->ClientTravel(ConnectInfo, ETravelType::TRAVEL_Absolute);
					OnJoinSessionComplete.Broadcast(true);
					return;
				}
			}
		}
	}

	SetConnectionStatus(EOEFConnectionState::Error, TEXT("Failed to join selected LAN session."));
	OnJoinSessionComplete.Broadcast(false);
}

void UOEFSessionSubsystem::HandleDestroySessionComplete(FName SessionName, bool bWasSuccessful)
{
	if (bCreateSessionOnDestroy)
	{
		bCreateSessionOnDestroy = false;
		CreateSessionInternal();
		return;
	}

	SetConnectionStatus(EOEFConnectionState::Idle, TEXT("Session closed."));
	OnDestroySessionComplete.Broadcast(bWasSuccessful);

	if (bReturnToMenuOnDestroy)
	{
		bReturnToMenuOnDestroy = false;
		if (const UGameInstance* GI = GetGameInstance())
		{
			UGameplayStatics::OpenLevel(GI->GetWorld(), MainMenuMapName);
		}
	}
}

void UOEFSessionSubsystem::HandleNetworkFailure(UWorld* World, UNetDriver* NetDriver, ENetworkFailure::Type FailureType, const FString& ErrorString)
{
	ClearConnectionTimeout();

	const FString FriendlyMessage = FString::Printf(TEXT("Network error (%s): %s"), ENetworkFailure::ToString(FailureType), *ErrorString);
	UE_LOG(LogOEFNet, Error, TEXT("%s"), *FriendlyMessage);
	SetConnectionStatus(EOEFConnectionState::Error, FriendlyMessage);

	bReturnToMenuOnDestroy = true;
	DestroyCurrentSession();
}

void UOEFSessionSubsystem::HandleTravelFailure(UWorld* World, ETravelFailure::Type FailureType, const FString& ErrorString)
{
	ClearConnectionTimeout();

	const FString FriendlyMessage = FString::Printf(TEXT("Travel failed (%s): %s"), ETravelFailure::ToString(FailureType), *ErrorString);
	UE_LOG(LogOEFNet, Error, TEXT("%s"), *FriendlyMessage);
	SetConnectionStatus(EOEFConnectionState::Error, FriendlyMessage);
}

void UOEFSessionSubsystem::HandleConnectionTimeout()
{
	SetConnectionStatus(EOEFConnectionState::Error, TEXT("Connection timed out. Check host IP, LAN connection, and Windows Firewall (UDP 7777)."));
}
