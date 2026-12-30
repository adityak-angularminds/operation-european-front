#include "GameModes/OEFGameStateBase.h"
#include "Teams/OEFPlayerState.h"
#include "Net/UnrealNetwork.h"

AOEFGameStateBase::AOEFGameStateBase()
{
}

void AOEFGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AOEFGameStateBase, MatchPhase);
	DOREPLIFETIME(AOEFGameStateBase, AlliedScore);
	DOREPLIFETIME(AOEFGameStateBase, AxisScore);
	DOREPLIFETIME(AOEFGameStateBase, RemainingMatchTime);
	DOREPLIFETIME(AOEFGameStateBase, KillLimit);
	DOREPLIFETIME(AOEFGameStateBase, WinningTeam);
}

void AOEFGameStateBase::SetMatchPhase(EOEFMatchPhase NewPhase)
{
	if (HasAuthority())
	{
		MatchPhase = NewPhase;
	}
}

void AOEFGameStateBase::AddTeamScore(EOEFTeam Team, int32 Delta)
{
	if (!HasAuthority())
	{
		return;
	}

	if (Team == EOEFTeam::Allied)
	{
		AlliedScore += Delta;
	}
	else if (Team == EOEFTeam::Axis)
	{
		AxisScore += Delta;
	}
}

void AOEFGameStateBase::SetRemainingMatchTime(float NewSeconds)
{
	if (HasAuthority())
	{
		RemainingMatchTime = FMath::Max(0.0f, NewSeconds);
	}
}

void AOEFGameStateBase::SetKillLimit(int32 NewKillLimit)
{
	if (HasAuthority())
	{
		KillLimit = FMath::Max(1, NewKillLimit);
	}
}

void AOEFGameStateBase::SetWinningTeam(EOEFTeam NewWinningTeam)
{
	if (HasAuthority())
	{
		WinningTeam = NewWinningTeam;
		OnMatchEnded.Broadcast(WinningTeam);
	}
}

void AOEFGameStateBase::OnRep_WinningTeam()
{
	if (MatchPhase == EOEFMatchPhase::PostMatch)
	{
		OnMatchEnded.Broadcast(WinningTeam);
	}
}

TArray<AOEFPlayerState*> AOEFGameStateBase::GetSortedScoreboard(EOEFTeam FilterTeam) const
{
	TArray<AOEFPlayerState*> Result;
	for (APlayerState* BasePS : PlayerArray)
	{
		if (AOEFPlayerState* OEFPS = Cast<AOEFPlayerState>(BasePS))
		{
			if (FilterTeam == EOEFTeam::None || OEFPS->GetTeam() == FilterTeam)
			{
				Result.Add(OEFPS);
			}
		}
	}

	Result.Sort([](const AOEFPlayerState& A, const AOEFPlayerState& B)
	{
		if (A.GetPlayerScore() != B.GetPlayerScore())
		{
			return A.GetPlayerScore() > B.GetPlayerScore();
		}
		if (A.GetKills() != B.GetKills())
		{
			return A.GetKills() > B.GetKills();
		}
		return A.GetDeaths() < B.GetDeaths();
	});

	return Result;
}
