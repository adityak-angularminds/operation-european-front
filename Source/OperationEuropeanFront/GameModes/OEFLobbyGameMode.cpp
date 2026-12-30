#include "GameModes/OEFLobbyGameMode.h"
#include "GameModes/OEFLobbyGameState.h"
#include "Characters/OEFPlayerController.h"
#include "Networking/OEFSessionSubsystem.h"
#include "Teams/OEFPlayerState.h"
#include "OperationEuropeanFront.h"
#include "Engine/GameInstance.h"

AOEFLobbyGameMode::AOEFLobbyGameMode()
{
	GameStateClass = AOEFLobbyGameState::StaticClass();
	bUseSeamlessTravel = true;
}

void AOEFLobbyGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	if (const UGameInstance* GI = GetGameInstance())
	{
		if (const UOEFSessionSubsystem* SessionSys = GI->GetSubsystem<UOEFSessionSubsystem>())
		{
			MaxPlayers = FMath::Clamp(SessionSys->GetActiveHostSettings().MaxPlayers, 2, 16);
		}
	}
}

void AOEFLobbyGameMode::PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	if (bMatchStarting)
	{
		ErrorMessage = TEXT("Match is already starting. Please wait.");
		return;
	}

	const int32 CurrentCount = GameState ? GameState->PlayerArray.Num() : 0;
	if (CurrentCount >= MaxPlayers)
	{
		ErrorMessage = TEXT("Server is full.");
		return;
	}

	Super::PreLogin(Options, Address, UniqueId, ErrorMessage);
}

void AOEFLobbyGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	AOEFPlayerController* OEFPC = Cast<AOEFPlayerController>(NewPlayer);
	AOEFPlayerState* OEFPS = OEFPC ? OEFPC->GetPlayerState<AOEFPlayerState>() : nullptr;
	if (OEFPS)
	{
		const bool bIsHost = OEFPC->IsLocalController() && GetNetMode() != NM_DedicatedServer;
		OEFPS->SetIsHost(bIsHost);
		OEFPS->SetReady(bIsHost);
	}

	if (AOEFLobbyGameState* LobbyGS = GetGameState<AOEFLobbyGameState>())
	{
		if (const UGameInstance* GI = GetGameInstance())
		{
			if (const UOEFSessionSubsystem* SessionSys = GI->GetSubsystem<UOEFSessionSubsystem>())
			{
				LobbyGS->ApplyLobbySettings(SessionSys->GetActiveHostSettings());
			}
		}
		EvaluateAllPlayersReady();
	}
}

void AOEFLobbyGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);
	EvaluateAllPlayersReady();
}

bool AOEFLobbyGameMode::IsHostController(const AOEFPlayerController* PC) const
{
	if (!PC)
	{
		return false;
	}
	const AOEFPlayerState* PS = PC->GetPlayerState<AOEFPlayerState>();
	return PS && PS->IsHost();
}

void AOEFLobbyGameMode::HandleSetPlayerReady(AOEFPlayerController* RequestingPlayer, bool bNewReady)
{
	if (AOEFPlayerState* PS = RequestingPlayer ? RequestingPlayer->GetPlayerState<AOEFPlayerState>() : nullptr)
	{
		PS->SetReady(bNewReady);
		EvaluateAllPlayersReady();
	}
}

void AOEFLobbyGameMode::HandleRequestTeamSwitch(AOEFPlayerController* RequestingPlayer, EOEFTeam RequestedTeam)
{
	if (bMatchStarting || !RequestingPlayer)
	{
		return;
	}

	if (RequestedTeam != EOEFTeam::Allied && RequestedTeam != EOEFTeam::Axis)
	{
		return;
	}

	if (AOEFPlayerState* PS = RequestingPlayer->GetPlayerState<AOEFPlayerState>())
	{
		PS->SetTeam(RequestedTeam);
		if (AOEFLobbyGameState* LobbyGS = GetGameState<AOEFLobbyGameState>())
		{
			LobbyGS->NotifyLobbyUpdated();
		}
	}
}

void AOEFLobbyGameMode::HandleHostUpdateSettings(AOEFPlayerController* RequestingPlayer, const FOEFHostSettings& NewSettings)
{
	if (!IsHostController(RequestingPlayer))
	{
		if (RequestingPlayer)
		{
			RequestingPlayer->ClientReceiveStatusMessage(TEXT("Only the host can change lobby settings."));
		}
		return;
	}

	MaxPlayers = FMath::Clamp(NewSettings.MaxPlayers, 2, 16);

	if (AOEFLobbyGameState* LobbyGS = GetGameState<AOEFLobbyGameState>())
	{
		LobbyGS->ApplyLobbySettings(NewSettings);
	}

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UOEFSessionSubsystem* SessionSys = GI->GetSubsystem<UOEFSessionSubsystem>())
		{
			SessionSys->UpdateSessionSettings(NewSettings);
		}
	}
}

void AOEFLobbyGameMode::HandleHostStartMatch(AOEFPlayerController* RequestingPlayer)
{
	if (!IsHostController(RequestingPlayer))
	{
		if (RequestingPlayer)
		{
			RequestingPlayer->ClientReceiveStatusMessage(TEXT("Only the host can start the match."));
		}
		return;
	}

	if (bMatchStarting)
	{
		return;
	}

	const int32 PlayerCount = GameState ? GameState->PlayerArray.Num() : 0;
	if (PlayerCount < MinPlayersToStart)
	{
		RequestingPlayer->ClientReceiveStatusMessage(FString::Printf(TEXT("Need at least %d player(s) to start."), MinPlayersToStart));
		return;
	}

	bMatchStarting = true;

	FString TargetMap = TEXT("L_EuropeanVillage");
	EOEFGameModeType TargetMode = EOEFGameModeType::TeamDeathmatch;
	if (AOEFLobbyGameState* LobbyGS = GetGameState<AOEFLobbyGameState>())
	{
		LobbyGS->SetMatchPhase(EOEFMatchPhase::WaitingToStart);
		TargetMap = LobbyGS->GetSelectedMapName();
		TargetMode = LobbyGS->GetSelectedGameMode();
	}

	const FString TravelURL = FString::Printf(TEXT("%s?listen?game=%s"),
		*ResolveMapTravelPath(TargetMap),
		*ResolveGameModeClassPath(TargetMode));
	UE_LOG(LogOEFNet, Log, TEXT("Host starting match -> ServerTravel(%s)"), *TravelURL);
	if (UWorld* World = GetWorld())
	{
		World->ServerTravel(TravelURL);
	}
}

void AOEFLobbyGameMode::EvaluateAllPlayersReady()
{
	AOEFLobbyGameState* LobbyGS = GetGameState<AOEFLobbyGameState>();
	if (!LobbyGS)
	{
		return;
	}

	bool bAllReady = LobbyGS->PlayerArray.Num() > 0;
	for (APlayerState* BasePS : LobbyGS->PlayerArray)
	{
		const AOEFPlayerState* OEFPS = Cast<AOEFPlayerState>(BasePS);
		if (!OEFPS || !OEFPS->IsReady())
		{
			bAllReady = false;
			break;
		}
	}

	LobbyGS->SetAllPlayersReady(bAllReady);
}

FString AOEFLobbyGameMode::ResolveMapTravelPath(const FString& MapShortName) const
{
	if (MapShortName.StartsWith(TEXT("/Game/")))
	{
		return MapShortName;
	}
	if (MapShortName == TEXT("L_EuropeanVillage"))
	{
		return TEXT("/Game/Maps/EuropeanVillage/L_EuropeanVillage");
	}
	if (MapShortName == TEXT("L_ForestBattlefield"))
	{
		return TEXT("/Game/Maps/ForestBattlefield/L_ForestBattlefield");
	}
	if (MapShortName == TEXT("L_DestroyedCity"))
	{
		return TEXT("/Game/Maps/DestroyedCity/L_DestroyedCity");
	}
	if (MapShortName == TEXT("L_MilitaryBase"))
	{
		return TEXT("/Game/Maps/MilitaryBase/L_MilitaryBase");
	}

	return TEXT("/Game/Maps/EuropeanVillage/L_EuropeanVillage");
}

FString AOEFLobbyGameMode::ResolveGameModeClassPath(EOEFGameModeType Mode) const
{
	switch (Mode)
	{
	case EOEFGameModeType::FreeForAll:
		return TEXT("/Script/OperationEuropeanFront.OEFFreeForAllGameMode");
	case EOEFGameModeType::CaptureTheFlag:
		return TEXT("/Script/OperationEuropeanFront.OEFCaptureTheFlagGameMode");
	case EOEFGameModeType::ObjectiveControl:
		return TEXT("/Script/OperationEuropeanFront.OEFObjectiveControlGameMode");
	case EOEFGameModeType::TeamDeathmatch:
	default:
		return TEXT("/Script/OperationEuropeanFront.OEFTeamDeathmatchGameMode");
	}
}
