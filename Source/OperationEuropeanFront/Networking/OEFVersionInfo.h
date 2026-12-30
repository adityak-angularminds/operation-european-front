#pragma once

#include "CoreMinimal.h"

/**
 * Cross-platform game, protocol, and content version constants.
 * All Windows, Linux, and macOS builds must match ProtocolVersion and ContentVersion
 * to join the same LAN multiplayer session.
 */
namespace OEFVersion
{
	inline const FString GameVersion = TEXT("0.2.0-crossplatform");
	inline constexpr int32 ProtocolVersion = 1;
	inline constexpr int32 ContentVersion = 1;

	inline bool IsCompatible(int32 RemoteProtocolVersion, int32 RemoteContentVersion)
	{
		return RemoteProtocolVersion == ProtocolVersion && RemoteContentVersion == ContentVersion;
	}
}
