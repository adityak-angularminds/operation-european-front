#pragma once

#include "CoreMinimal.h"
#include "OEFTypes.generated.h"

/**
 * Original WWII-inspired factions for Operation: European Front.
 */
UENUM(BlueprintType)
enum class EOEFTeam : uint8
{
	None        UMETA(DisplayName = "Unassigned"),
	Allied      UMETA(DisplayName = "Allied Forces"),
	Axis        UMETA(DisplayName = "Axis Forces"),
	Spectator   UMETA(DisplayName = "Spectator")
};

/**
 * Supported multiplayer game modes.
 */
UENUM(BlueprintType)
enum class EOEFGameModeType : uint8
{
	TeamDeathmatch      UMETA(DisplayName = "Team Deathmatch"),
	FreeForAll          UMETA(DisplayName = "Free For All"),
	CaptureTheFlag      UMETA(DisplayName = "Capture The Flag"),
	ObjectiveControl    UMETA(DisplayName = "Objective Control")
};

/**
 * Replicated match lifecycle phases.
 */
UENUM(BlueprintType)
enum class EOEFMatchPhase : uint8
{
	Lobby           UMETA(DisplayName = "Lobby"),
	WaitingToStart  UMETA(DisplayName = "Waiting To Start"),
	InProgress      UMETA(DisplayName = "In Progress"),
	PostMatch       UMETA(DisplayName = "Post Match")
};

/**
 * Character locomotion states exposed to movement and animation systems.
 */
UENUM(BlueprintType)
enum class EOEFMovementState : uint8
{
	Idle        UMETA(DisplayName = "Idle"),
	Walking     UMETA(DisplayName = "Walking"),
	Running     UMETA(DisplayName = "Running"),
	Sprinting   UMETA(DisplayName = "Sprinting"),
	Crouching   UMETA(DisplayName = "Crouching"),
	InAir       UMETA(DisplayName = "In Air")
};

/**
 * High-level LAN session / connection lifecycle state for UI feedback.
 */
UENUM(BlueprintType)
enum class EOEFConnectionState : uint8
{
	Idle                UMETA(DisplayName = "Idle"),
	CreatingSession     UMETA(DisplayName = "Creating Session"),
	Hosting             UMETA(DisplayName = "Hosting"),
	SearchingSessions   UMETA(DisplayName = "Searching LAN"),
	JoiningSession      UMETA(DisplayName = "Joining Session"),
	ConnectingByIP      UMETA(DisplayName = "Connecting by IP"),
	Connected           UMETA(DisplayName = "Connected"),
	Disconnecting       UMETA(DisplayName = "Disconnecting"),
	Error               UMETA(DisplayName = "Error")
};

/**
 * Configuration passed when hosting a LAN session.
 */
USTRUCT(BlueprintType)
struct FOEFHostSettings
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Session")
	FString ServerName = TEXT("European Front LAN Server");

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Session")
	FString MapName = TEXT("L_EuropeanVillage");

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Session")
	EOEFGameModeType GameMode = EOEFGameModeType::TeamDeathmatch;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Session", meta = (ClampMin = "2", ClampMax = "16"))
	int32 MaxPlayers = 16;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Session", meta = (ClampMin = "60", ClampMax = "3600"))
	int32 MatchDurationSeconds = 600;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Session")
	bool bAutoBalanceTeams = true;
};

/**
 * Discovered LAN session summary exposed to the Server Browser UI.
 */
USTRUCT(BlueprintType)
struct FOEFSessionResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	int32 SearchResultIndex = INDEX_NONE;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	FString ServerName;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	FString HostName;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	FString MapName;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	FString GameModeName;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	int32 CurrentPlayers = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	int32 MaxPlayers = 16;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	int32 PingMs = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	FString HostPlatform;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	FString GameVersion;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	int32 ProtocolVersion = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	int32 ContentVersion = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	bool bIsVersionCompatible = false;

	UPROPERTY(BlueprintReadOnly, Category = "Session")
	double LastSeenTimeSeconds = 0.0;
};
