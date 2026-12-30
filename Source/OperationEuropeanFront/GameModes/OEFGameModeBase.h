#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Teams/OEFTypes.h"
#include "OEFGameModeBase.generated.h"

/**
 * Server-authoritative base GameMode for Operation: European Front.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AOEFGameModeBase();

	virtual void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage) override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;

	UFUNCTION(BlueprintCallable, Category = "OEF|Match")
	EOEFTeam ChooseBalancedTeam() const;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Rules")
	EOEFGameModeType GameModeType = EOEFGameModeType::TeamDeathmatch;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Rules")
	int32 MaxPlayers = 16;
};
