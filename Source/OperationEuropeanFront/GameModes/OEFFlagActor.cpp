#include "GameModes/OEFFlagActor.h"
#include "GameModes/OEFCaptureTheFlagGameMode.h"
#include "Teams/OEFPlayerState.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"

AOEFFlagActor::AOEFFlagActor()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(true);

	TriggerSphere = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerSphere"));
	TriggerSphere->InitSphereRadius(110.0f);
	TriggerSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = TriggerSphere;

	FlagMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FlagMesh"));
	FlagMesh->SetupAttachment(RootComponent);
	FlagMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AOEFFlagActor::BeginPlay()
{
	Super::BeginPlay();
	BaseTransform = GetActorTransform();

	if (HasAuthority())
	{
		TriggerSphere->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::HandleOverlap);
	}
}

void AOEFFlagActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AOEFFlagActor, FlagState);
	DOREPLIFETIME(AOEFFlagActor, CarrierPawn);
}

void AOEFFlagActor::ReturnToBase()
{
	if (!HasAuthority())
	{
		return;
	}

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	CarrierPawn = nullptr;
	FlagState = EOEFFlagState::AtBase;
	SetActorTransform(BaseTransform);
}

void AOEFFlagActor::DropFlag()
{
	if (!HasAuthority() || FlagState != EOEFFlagState::Carried)
	{
		return;
	}

	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	CarrierPawn = nullptr;
	FlagState = EOEFFlagState::Dropped;
}

void AOEFFlagActor::HandleOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority())
	{
		return;
	}

	APawn* OverlappingPawn = Cast<APawn>(OtherActor);
	const AOEFPlayerState* PS = OverlappingPawn ? OverlappingPawn->GetPlayerState<AOEFPlayerState>() : nullptr;
	if (!PS || PS->GetTeam() == EOEFTeam::None)
	{
		return;
	}

	AOEFCaptureTheFlagGameMode* CTF = GetWorld() ? GetWorld()->GetAuthGameMode<AOEFCaptureTheFlagGameMode>() : nullptr;

	// Friendly player interacts with own flag
	if (PS->GetTeam() == OwningTeam)
	{
		if (FlagState == EOEFFlagState::Dropped)
		{
			ReturnToBase();
		}
		else if (FlagState == EOEFFlagState::AtBase && CTF)
		{
			CTF->TryScoreFlagCapture(OverlappingPawn, OwningTeam);
		}
		return;
	}

	// Enemy player picks up flag
	if (FlagState != EOEFFlagState::Carried)
	{
		FlagState = EOEFFlagState::Carried;
		CarrierPawn = OverlappingPawn;
		AttachToActor(OverlappingPawn, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	}
}
