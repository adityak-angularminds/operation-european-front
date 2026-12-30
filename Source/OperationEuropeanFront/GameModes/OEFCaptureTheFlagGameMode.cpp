#include "GameModes/OEFCaptureTheFlagGameMode.h"
#include "GameModes/OEFFlagActor.h"
#include "GameModes/OEFGameStateBase.h"
#include "Teams/OEFPlayerState.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"

AOEFCaptureTheFlagGameMode::AOEFCaptureTheFlagGameMode()
{
	GameModeType = EOEFGameModeType::CaptureTheFlag;
}

void AOEFCaptureTheFlagGameMode::StartPlay()
{
	Super::StartPlay();

	if (AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>())
	{
		GS->SetKillLimit(CaptureLimit);
	}
}

void AOEFCaptureTheFlagGameMode::NotifyPlayerKilled(AController* VictimController, AController* KillerController)
{
	if (APawn* VictimPawn = VictimController ? VictimController->GetPawn() : nullptr)
	{
		TArray<AActor*> AttachedActors;
		VictimPawn->GetAttachedActors(AttachedActors);
		for (AActor* Attached : AttachedActors)
		{
			if (AOEFFlagActor* Flag = Cast<AOEFFlagActor>(Attached))
			{
				Flag->DropFlag();
			}
		}
	}

	Super::NotifyPlayerKilled(VictimController, KillerController);
}

void AOEFCaptureTheFlagGameMode::TryScoreFlagCapture(APawn* CarrierPawn, EOEFTeam CapturingTeam)
{
	AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>();
	if (!CarrierPawn || !GS || GS->GetMatchPhase() != EOEFMatchPhase::InProgress)
	{
		return;
	}

	TArray<AActor*> AttachedActors;
	CarrierPawn->GetAttachedActors(AttachedActors);
	for (AActor* Attached : AttachedActors)
	{
		AOEFFlagActor* CarriedFlag = Cast<AOEFFlagActor>(Attached);
		if (CarriedFlag && CarriedFlag->GetOwningTeam() != CapturingTeam)
		{
			CarriedFlag->ReturnToBase();
			GS->AddTeamScore(CapturingTeam, 1);

			if (AOEFPlayerState* PS = CarrierPawn->GetPlayerState<AOEFPlayerState>())
			{
				PS->AddPlayerScore(PointsPerCapture);
			}

			if (GS->GetAlliedScore() >= CaptureLimit)
			{
				EndMatch(EOEFTeam::Allied);
			}
			else if (GS->GetAxisScore() >= CaptureLimit)
			{
				EndMatch(EOEFTeam::Axis);
			}
			break;
		}
	}
}
