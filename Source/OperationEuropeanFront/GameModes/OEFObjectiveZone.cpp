#include "GameModes/OEFObjectiveZone.h"
#include "GameModes/OEFObjectiveControlGameMode.h"
#include "Teams/OEFPlayerState.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

AOEFObjectiveZone::AOEFObjectiveZone()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	ZoneSphere = CreateDefaultSubobject<USphereComponent>(TEXT("ZoneSphere"));
	ZoneSphere->InitSphereRadius(350.0f);
	ZoneSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = ZoneSphere;
}

void AOEFObjectiveZone::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		GetWorldTimerManager().SetTimer(ZoneEvalTimerHandle, this, &ThisClass::EvaluateZoneControl, 0.5f, true);
	}
}

void AOEFObjectiveZone::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AOEFObjectiveZone, OwningTeam);
	DOREPLIFETIME(AOEFObjectiveZone, CaptureProgress);
}

void AOEFObjectiveZone::EvaluateZoneControl()
{
	TArray<AActor*> OverlappingActors;
	ZoneSphere->GetOverlappingActors(OverlappingActors, APawn::StaticClass());

	int32 AlliedCount = 0;
	int32 AxisCount = 0;

	for (AActor* Actor : OverlappingActors)
	{
		const APawn* Pawn = Cast<APawn>(Actor);
		const AOEFPlayerState* PS = Pawn ? Pawn->GetPlayerState<AOEFPlayerState>() : nullptr;
		if (!PS)
		{
			continue;
		}
		if (PS->GetTeam() == EOEFTeam::Allied)
		{
			++AlliedCount;
		}
		else if (PS->GetTeam() == EOEFTeam::Axis)
		{
			++AxisCount;
		}
	}

	const int32 NetPresence = AlliedCount - AxisCount;
	if (NetPresence != 0)
	{
		const float Delta = FMath::Sign(static_cast<float>(NetPresence)) * CaptureStepPerHalfSecond;
		CaptureProgress = FMath::Clamp(CaptureProgress + Delta, -1.0f, 1.0f);

		if (CaptureProgress >= 1.0f)
		{
			OwningTeam = EOEFTeam::Allied;
		}
		else if (CaptureProgress <= -1.0f)
		{
			OwningTeam = EOEFTeam::Axis;
		}
		else if (FMath::Abs(CaptureProgress) < 0.05f)
		{
			OwningTeam = EOEFTeam::None;
		}
	}

	if (OwningTeam != EOEFTeam::None)
	{
		if (AOEFObjectiveControlGameMode* ObjGM = GetWorld() ? GetWorld()->GetAuthGameMode<AOEFObjectiveControlGameMode>() : nullptr)
		{
			ObjGM->AddObjectiveControlPoints(OwningTeam, 1);
		}
	}
}
