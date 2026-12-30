#include "Systems/OEFGameInstance.h"
#include "OperationEuropeanFront.h"

UOEFGameInstance::UOEFGameInstance()
{
}

void UOEFGameInstance::Init()
{
	Super::Init();
	UE_LOG(LogOEF, Log, TEXT("UOEFGameInstance initialized."));
}

void UOEFGameInstance::Shutdown()
{
	UE_LOG(LogOEF, Log, TEXT("UOEFGameInstance shutting down."));
	Super::Shutdown();
}
