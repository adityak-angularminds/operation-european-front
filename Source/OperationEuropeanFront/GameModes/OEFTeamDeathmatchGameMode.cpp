#include "GameModes/OEFTeamDeathmatchGameMode.h"
#include "GameModes/OEFGameStateBase.h"
#include "Teams/OEFPlayerState.h"

AOEFTeamDeathmatchGameMode::AOEFTeamDeathmatchGameMode()
{
	GameModeType = EOEFGameModeType::TeamDeathmatch;
}

void AOEFTeamDeathmatchGameMode::StartPlay()
{
	Super::StartPlay();

	if (AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>())
	{
		GS->SetKillLimit(KillLimit);
	}
}

void AOEFTeamDeathmatchGameMode::NotifyPlayerKilled(AController* VictimController, AController* KillerController)
{
	Super::NotifyPlayerKilled(VictimController, KillerController);

	AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>();
	if (!GS || GS->GetMatchPhase() != EOEFMatchPhase::InProgress)
	{
		return;
	}

	if (KillerController && KillerController != VictimController)
	{
		if (const AOEFPlayerState* KillerPS = KillerController->GetPlayerState<AOEFPlayerState>())
		{
			GS->AddTeamScore(KillerPS->GetTeam(), 1);
		}
	}

	if (GS->GetAlliedScore() >= KillLimit)
	{
		EndMatch(EOEFTeam::Allied);
	}
	else if (GS->GetAxisScore() >= KillLimit)
	{
		EndMatch(EOEFTeam::Axis);
	}
}
