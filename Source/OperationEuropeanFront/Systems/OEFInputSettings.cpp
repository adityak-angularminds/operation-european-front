#include "Systems/OEFInputSettings.h"
#include "Kismet/GameplayStatics.h"

const FString UOEFInputSettingsSave::SlotName = TEXT("OEF_InputSettings");

FOEFControllerSettings UOEFInputSettingsSave::LoadInputSettings()
{
	if (UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		if (const UOEFInputSettingsSave* Loaded = Cast<UOEFInputSettingsSave>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex)))
		{
			return Loaded->Settings;
		}
	}

	return FOEFControllerSettings();
}

bool UOEFInputSettingsSave::SaveInputSettings(const FOEFControllerSettings& InSettings)
{
	UOEFInputSettingsSave* SaveObj = Cast<UOEFInputSettingsSave>(UGameplayStatics::CreateSaveGameObject(UOEFInputSettingsSave::StaticClass()));
	if (!SaveObj)
	{
		return false;
	}

	SaveObj->Settings = InSettings;
	return UGameplayStatics::SaveGameToSlot(SaveObj, SlotName, UserIndex);
}
