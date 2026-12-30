#include "GameModes/OEFFreeForAllGameMode.h"
#include "GameModes/OEFGameStateBase.h"
#include "Teams/OEFPlayerState.h"

AOEFFreeForAllGameMode::AOEFFreeForAllGameMode()
{
	GameModeType = EOEFGameModeType::FreeForAll;
}

void AOEFFreeForAllGameMode::StartPlay()
{
	Super::StartPlay();

	if (AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>())
	{
		GS->SetKillLimit(KillLimit);
	}
}

void AOEFFreeForAllGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (AOEFPlayerState* PS = NewPlayer ? NewPlayer->GetPlayerState<AOEFPlayerState>() : nullptr)
	{
		PS->SetTeam(EOEFTeam::None);
	}
}

void AOEFFreeForAllGameMode::NotifyPlayerKilled(AController* VictimController, AController* KillerController)
{
	Super::NotifyPlayerKilled(VictimController, KillerController);

	const AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>();
	if (!GS || GS->GetMatchPhase() != EOEFMatchPhase::InProgress)
	{
		return;
	}

	if (KillerController && KillerController != VictimController)
	{
		if (const AOEFPlayerState* KillerPS = KillerController->GetPlayerState<AOEFPlayerState>())
		{
			if (KillerPS->GetKills() >= KillLimit)
			{
				EndMatch(EOEFTeam::None);
			}
		}
	}
}
