#include "GameModes/OEFObjectiveControlGameMode.h"
#include "GameModes/OEFGameStateBase.h"

AOEFObjectiveControlGameMode::AOEFObjectiveControlGameMode()
{
	GameModeType = EOEFGameModeType::ObjectiveControl;
}

void AOEFObjectiveControlGameMode::StartPlay()
{
	Super::StartPlay();

	if (AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>())
	{
		GS->SetKillLimit(ScoreLimit);
	}
}

void AOEFObjectiveControlGameMode::AddObjectiveControlPoints(EOEFTeam ControllingTeam, int32 Points)
{
	AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>();
	if (!GS || GS->GetMatchPhase() != EOEFMatchPhase::InProgress)
	{
		return;
	}

	GS->AddTeamScore(ControllingTeam, Points);

	if (GS->GetAlliedScore() >= ScoreLimit)
	{
		EndMatch(EOEFTeam::Allied);
	}
	else if (GS->GetAxisScore() >= ScoreLimit)
	{
		EndMatch(EOEFTeam::Axis);
	}
}
