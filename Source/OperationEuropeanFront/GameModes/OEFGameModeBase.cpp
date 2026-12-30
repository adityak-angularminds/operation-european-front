#include "GameModes/OEFGameModeBase.h"
#include "GameModes/OEFGameStateBase.h"
#include "Networking/OEFVersionInfo.h"
#include "Teams/OEFPlayerState.h"
#include "Characters/OEFPlayerController.h"
#include "Characters/OEFCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "OperationEuropeanFront.h"

AOEFGameModeBase::AOEFGameModeBase()
{
	GameStateClass = AOEFGameStateBase::StaticClass();
	PlayerStateClass = AOEFPlayerState::StaticClass();
	PlayerControllerClass = AOEFPlayerController::StaticClass();
	DefaultPawnClass = AOEFCharacter::StaticClass();
	bUseSeamlessTravel = true;
}

void AOEFGameModeBase::PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	if (UGameplayStatics::HasOption(Options, TEXT("proto")) || UGameplayStatics::HasOption(Options, TEXT("content")))
	{
		const int32 ClientProto = UGameplayStatics::GetIntOption(Options, TEXT("proto"), -1);
		const int32 ClientContent = UGameplayStatics::GetIntOption(Options, TEXT("content"), -1);
		if (!OEFVersion::IsCompatible(ClientProto, ClientContent))
		{
			ErrorMessage = TEXT("Your game version is incompatible with this server.");
			UE_LOG(LogOEFNet, Warning, TEXT("Rejected client %s: incompatible version (proto=%d, content=%d)"), *Address, ClientProto, ClientContent);
			return;
		}
	}

	Super::PreLogin(Options, Address, UniqueId, ErrorMessage);
}

void AOEFGameModeBase::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (AOEFPlayerState* PS = NewPlayer ? NewPlayer->GetPlayerState<AOEFPlayerState>() : nullptr)
	{
		if (PS->GetTeam() == EOEFTeam::None)
		{
			PS->SetTeam(ChooseBalancedTeam());
		}
		UE_LOG(LogOEFNet, Log, TEXT("Player %s logged in -> assigned team %d"), *PS->GetPlayerName(), static_cast<int32>(PS->GetTeam()));
	}
}

void AOEFGameModeBase::Logout(AController* Exiting)
{
	UE_LOG(LogOEFNet, Log, TEXT("Controller %s logged out."), *GetNameSafe(Exiting));
	Super::Logout(Exiting);
}

EOEFTeam AOEFGameModeBase::ChooseBalancedTeam() const
{
	int32 AlliedCount = 0;
	int32 AxisCount = 0;

	if (const AGameStateBase* GS = GameState)
	{
		for (APlayerState* BasePS : GS->PlayerArray)
		{
			if (const AOEFPlayerState* OEFPS = Cast<AOEFPlayerState>(BasePS))
			{
				if (OEFPS->GetTeam() == EOEFTeam::Allied)
				{
					++AlliedCount;
				}
				else if (OEFPS->GetTeam() == EOEFTeam::Axis)
				{
					++AxisCount;
				}
			}
		}
	}

	return (AlliedCount <= AxisCount) ? EOEFTeam::Allied : EOEFTeam::Axis;
}
