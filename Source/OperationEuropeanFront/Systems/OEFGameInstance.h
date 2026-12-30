#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "OEFGameInstance.generated.h"

/**
 * Root GameInstance for Operation: European Front.
 * Persists across level transitions and coordinates subsystems.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API UOEFGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UOEFGameInstance();

	virtual void Init() override;
	virtual void Shutdown() override;
};
