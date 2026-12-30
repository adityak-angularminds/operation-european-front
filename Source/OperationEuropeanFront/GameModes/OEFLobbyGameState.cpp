#include "GameModes/OEFLobbyGameState.h"
#include "Net/UnrealNetwork.h"

AOEFLobbyGameState::AOEFLobbyGameState()
{
	MatchPhase = EOEFMatchPhase::Lobby;
}

void AOEFLobbyGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AOEFLobbyGameState, LobbyServerName);
	DOREPLIFETIME(AOEFLobbyGameState, SelectedMapName);
	DOREPLIFETIME(AOEFLobbyGameState, SelectedGameMode);
	DOREPLIFETIME(AOEFLobbyGameState, MaxPlayers);
	DOREPLIFETIME(AOEFLobbyGameState, MatchDurationSeconds);
	DOREPLIFETIME(AOEFLobbyGameState, bAutoBalanceTeams);
	DOREPLIFETIME(AOEFLobbyGameState, bAllPlayersReady);
}

void AOEFLobbyGameState::AddPlayerState(APlayerState* PlayerState)
{
	Super::AddPlayerState(PlayerState);
	NotifyLobbyUpdated();
}

void AOEFLobbyGameState::RemovePlayerState(APlayerState* PlayerState)
{
	Super::RemovePlayerState(PlayerState);
	NotifyLobbyUpdated();
}

void AOEFLobbyGameState::ApplyLobbySettings(const FOEFHostSettings& Settings)
{
	if (!HasAuthority())
	{
		return;
	}

	LobbyServerName = Settings.ServerName;
	SelectedMapName = Settings.MapName;
	SelectedGameMode = Settings.GameMode;
	MaxPlayers = FMath::Clamp(Settings.MaxPlayers, 2, 16);
	MatchDurationSeconds = FMath::Clamp(Settings.MatchDurationSeconds, 60, 3600);
	bAutoBalanceTeams = Settings.bAutoBalanceTeams;
	NotifyLobbyUpdated();
}

void AOEFLobbyGameState::SetAllPlayersReady(bool bReady)
{
	if (HasAuthority())
	{
		bAllPlayersReady = bReady;
		NotifyLobbyUpdated();
	}
}

void AOEFLobbyGameState::NotifyLobbyUpdated()
{
	OnLobbyStateUpdated.Broadcast();
}

void AOEFLobbyGameState::OnRep_LobbySettings()
{
	NotifyLobbyUpdated();
}
