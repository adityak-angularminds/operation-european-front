#include "Teams/OEFPlayerState.h"
#include "Net/UnrealNetwork.h"

AOEFPlayerState::AOEFPlayerState()
{
}

void AOEFPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AOEFPlayerState, Team);
	DOREPLIFETIME(AOEFPlayerState, bIsReady);
	DOREPLIFETIME(AOEFPlayerState, bIsHost);
	DOREPLIFETIME(AOEFPlayerState, Kills);
	DOREPLIFETIME(AOEFPlayerState, Deaths);
	DOREPLIFETIME(AOEFPlayerState, PlayerScore);
}

void AOEFPlayerState::SetTeam(EOEFTeam NewTeam)
{
	if (HasAuthority())
	{
		Team = NewTeam;
		OnPlayerLobbyInfoUpdated.Broadcast();
	}
}

void AOEFPlayerState::SetReady(bool bReady)
{
	if (HasAuthority())
	{
		bIsReady = bReady;
		OnPlayerLobbyInfoUpdated.Broadcast();
	}
}

void AOEFPlayerState::SetIsHost(bool bNewIsHost)
{
	if (HasAuthority())
	{
		bIsHost = bNewIsHost;
		OnPlayerLobbyInfoUpdated.Broadcast();
	}
}

void AOEFPlayerState::AddKill()
{
	if (HasAuthority())
	{
		++Kills;
	}
}

void AOEFPlayerState::AddDeath()
{
	if (HasAuthority())
	{
		++Deaths;
	}
}

void AOEFPlayerState::AddPlayerScore(int32 Delta)
{
	if (HasAuthority())
	{
		PlayerScore += Delta;
	}
}

void AOEFPlayerState::OnRep_LobbyInfo()
{
	OnPlayerLobbyInfoUpdated.Broadcast();
}
