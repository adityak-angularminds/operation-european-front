#include "GameModes/OEFMatchGameModeBase.h"
#include "GameModes/OEFGameStateBase.h"
#include "Networking/OEFSessionSubsystem.h"
#include "Teams/OEFPlayerState.h"
#include "OperationEuropeanFront.h"
#include "Engine/GameInstance.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerStart.h"
#include "TimerManager.h"

AOEFMatchGameModeBase::AOEFMatchGameModeBase()
{
}

void AOEFMatchGameModeBase::StartPlay()
{
	Super::StartPlay();

	float Duration = DefaultMatchDurationSeconds;
	if (const UGameInstance* GI = GetGameInstance())
	{
		if (const UOEFSessionSubsystem* SessionSys = GI->GetSubsystem<UOEFSessionSubsystem>())
		{
			const int32 SessionDuration = SessionSys->GetActiveHostSettings().MatchDurationSeconds;
			if (SessionDuration > 0)
			{
				Duration = static_cast<float>(SessionDuration);
			}
		}
	}

	if (AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>())
	{
		GS->SetMatchPhase(EOEFMatchPhase::InProgress);
		GS->SetRemainingMatchTime(Duration);
	}

	GetWorldTimerManager().SetTimer(MatchTimerHandle, this, &ThisClass::TickMatchTimer, 1.0f, true);
}

float AOEFMatchGameModeBase::ComputeMinDistanceToEnemies(const FVector& Location, EOEFTeam FriendlyTeam) const
{
	float MinDistSq = TNumericLimits<float>::Max();

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		const APlayerController* PC = It->Get();
		const APawn* Pawn = PC ? PC->GetPawn() : nullptr;
		if (!Pawn)
		{
			continue;
		}

		const AOEFPlayerState* PS = PC->GetPlayerState<AOEFPlayerState>();
		if (ShouldUseTeamSpawns() && PS && FriendlyTeam != EOEFTeam::None && PS->GetTeam() == FriendlyTeam)
		{
			continue;
		}

		const float DistSq = FVector::DistSquared(Location, Pawn->GetActorLocation());
		if (DistSq < MinDistSq)
		{
			MinDistSq = DistSq;
		}
	}

	return MinDistSq;
}

AActor* AOEFMatchGameModeBase::FindPlayerStart_Implementation(AController* Player, const FString& IncomingName)
{
	const AOEFPlayerState* PS = Player ? Player->GetPlayerState<AOEFPlayerState>() : nullptr;
	const EOEFTeam PlayerTeam = PS ? PS->GetTeam() : EOEFTeam::None;

	FName DesiredTag = NAME_None;
	if (ShouldUseTeamSpawns())
	{
		DesiredTag = (PlayerTeam == EOEFTeam::Allied) ? FName(TEXT("Allied"))
			: (PlayerTeam == EOEFTeam::Axis) ? FName(TEXT("Axis"))
			: NAME_None;
	}

	TArray<APlayerStart*> MatchingStarts;
	TArray<APlayerStart*> FallbackStarts;

	for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
	{
		APlayerStart* Start = *It;
		if (!Start)
		{
			continue;
		}
		FallbackStarts.Add(Start);
		if (DesiredTag == NAME_None || Start->PlayerStartTag == DesiredTag)
		{
			MatchingStarts.Add(Start);
		}
	}

	const TArray<APlayerStart*>& Candidates = (MatchingStarts.Num() > 0) ? MatchingStarts : FallbackStarts;
	if (Candidates.Num() == 0)
	{
		return Super::FindPlayerStart_Implementation(Player, IncomingName);
	}

	// Pick the spawn point furthest from active enemy pawns to prevent spawn-camping.
	APlayerStart* BestStart = Candidates[0];
	float BestDistSq = -1.0f;
	for (APlayerStart* Candidate : Candidates)
	{
		const float DistSq = ComputeMinDistanceToEnemies(Candidate->GetActorLocation(), PlayerTeam);
		if (DistSq > BestDistSq)
		{
			BestDistSq = DistSq;
			BestStart = Candidate;
		}
	}

	return BestStart;
}

void AOEFMatchGameModeBase::Logout(AController* Exiting)
{
	if (FTimerHandle* Handle = RespawnTimers.Find(Exiting))
	{
		GetWorldTimerManager().ClearTimer(*Handle);
		RespawnTimers.Remove(Exiting);
	}

	Super::Logout(Exiting);
}

void AOEFMatchGameModeBase::NotifyPlayerKilled(AController* VictimController, AController* KillerController)
{
	const AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>();
	if (!GS || GS->GetMatchPhase() != EOEFMatchPhase::InProgress)
	{
		return;
	}

	if (AOEFPlayerState* VictimPS = VictimController ? VictimController->GetPlayerState<AOEFPlayerState>() : nullptr)
	{
		VictimPS->AddDeath();
	}

	if (KillerController && KillerController != VictimController)
	{
		if (AOEFPlayerState* KillerPS = KillerController->GetPlayerState<AOEFPlayerState>())
		{
			KillerPS->AddKill();
			KillerPS->AddPlayerScore(PointsPerKill);
		}
	}

	ScheduleRespawn(VictimController);
}

void AOEFMatchGameModeBase::ScheduleRespawn(AController* PlayerToRespawn)
{
	if (!PlayerToRespawn)
	{
		return;
	}

	FTimerHandle& Handle = RespawnTimers.FindOrAdd(PlayerToRespawn);
	FTimerDelegate RespawnDelegate = FTimerDelegate::CreateUObject(this, &ThisClass::RespawnPlayer, PlayerToRespawn);
	GetWorldTimerManager().SetTimer(Handle, RespawnDelegate, RespawnDelaySeconds, false);
}

void AOEFMatchGameModeBase::RespawnPlayer(AController* PlayerToRespawn)
{
	if (!PlayerToRespawn)
	{
		return;
	}

	RespawnTimers.Remove(PlayerToRespawn);

	const AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>();
	if (!GS || GS->GetMatchPhase() != EOEFMatchPhase::InProgress)
	{
		return;
	}

	if (APawn* OldPawn = PlayerToRespawn->GetPawn())
	{
		PlayerToRespawn->UnPossess();
		OldPawn->Destroy();
	}

	RestartPlayer(PlayerToRespawn);
}

void AOEFMatchGameModeBase::TickMatchTimer()
{
	AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>();
	if (!GS || GS->GetMatchPhase() != EOEFMatchPhase::InProgress)
	{
		GetWorldTimerManager().ClearTimer(MatchTimerHandle);
		return;
	}

	const float NewTime = GS->GetRemainingMatchTime() - 1.0f;
	GS->SetRemainingMatchTime(NewTime);

	if (NewTime <= 0.0f)
	{
		OnMatchTimerExpired();
	}
}

void AOEFMatchGameModeBase::OnMatchTimerExpired()
{
	EndMatch(DetermineWinnerByScore());
}

EOEFTeam AOEFMatchGameModeBase::DetermineWinnerByScore() const
{
	const AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>();
	if (!GS)
	{
		return EOEFTeam::None;
	}

	if (GS->GetAlliedScore() > GS->GetAxisScore())
	{
		return EOEFTeam::Allied;
	}
	if (GS->GetAxisScore() > GS->GetAlliedScore())
	{
		return EOEFTeam::Axis;
	}
	return EOEFTeam::None;
}

void AOEFMatchGameModeBase::EndMatch(EOEFTeam WinningTeam)
{
	GetWorldTimerManager().ClearTimer(MatchTimerHandle);

	for (auto& Pair : RespawnTimers)
	{
		GetWorldTimerManager().ClearTimer(Pair.Value);
	}
	RespawnTimers.Empty();

	if (AOEFGameStateBase* GS = GetGameState<AOEFGameStateBase>())
	{
		GS->SetMatchPhase(EOEFMatchPhase::PostMatch);
		GS->SetWinningTeam(WinningTeam);
	}

	UE_LOG(LogOEF, Log, TEXT("Match ended. Winning team: %d"), static_cast<int32>(WinningTeam));
}
