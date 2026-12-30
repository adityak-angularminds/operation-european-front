#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "OEFCharacterMovementComponent.generated.h"

/**
 * Network-predicted CharacterMovementComponent supporting tactical Walking,
 * Running, Sprinting, Crouching, Jumping, and smooth rotation.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API UOEFCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	UOEFCharacterMovementComponent();

	virtual float GetMaxSpeed() const override;
	virtual void UpdateFromCompressedFlags(uint8 Flags) override;
	virtual class FNetworkPredictionData_Client* GetPredictionData_Client() const override;

	UFUNCTION(BlueprintCallable, Category = "OEF|Movement")
	void SetSprinting(bool bNewSprinting);

	UFUNCTION(BlueprintCallable, Category = "OEF|Movement")
	void SetWalking(bool bNewWalking);

	UFUNCTION(BlueprintCallable, Category = "OEF|Movement")
	void SetAiming(bool bNewAiming);

	UFUNCTION(BlueprintPure, Category = "OEF|Movement")
	bool IsSprinting() const { return bWantsToSprint; }

	UFUNCTION(BlueprintPure, Category = "OEF|Movement")
	bool IsWalkingTactical() const { return bWantsToWalk; }

	UFUNCTION(BlueprintPure, Category = "OEF|Movement")
	bool IsAiming() const { return bIsAiming; }

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Movement|Speeds")
	float WalkSpeed = 220.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Movement|Speeds")
	float RunSpeed = 420.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Movement|Speeds")
	float SprintSpeed = 620.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Movement|Speeds")
	float AimSpeed = 260.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Movement|Rotation")
	FRotator FreeRotationRate = FRotator(0.0f, 540.0f, 0.0f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Movement|Rotation")
	FRotator AimRotationRate = FRotator(0.0f, 720.0f, 0.0f);

private:
	uint8 bWantsToSprint : 1;
	uint8 bWantsToWalk : 1;
	uint8 bIsAiming : 1;

	friend class FSavedMove_OEF;
};

class FSavedMove_OEF : public FSavedMove_Character
{
public:
	typedef FSavedMove_Character Super;

	virtual void Clear() override;
	virtual uint8 GetCompressedFlags() const override;
	virtual bool CanCombineWith(const FSavedMovePtr& NewMove, ACharacter* InCharacter, float MaxDelta) const override;
	virtual void SetMoveFor(ACharacter* C, float InDeltaTime, FVector const& NewAccel, class FNetworkPredictionData_Client_Character& ClientData) override;
	virtual void PrepMoveFor(ACharacter* C) override;

private:
	uint8 bSavedWantsToSprint : 1;
	uint8 bSavedWantsToWalk : 1;
	uint8 bSavedIsAiming : 1;
};

class FNetworkPredictionData_Client_OEF : public FNetworkPredictionData_Client_Character
{
public:
	typedef FNetworkPredictionData_Client_Character Super;

	FNetworkPredictionData_Client_OEF(const UCharacterMovementComponent& ClientMovement);
	virtual FSavedMovePtr AllocateNewMove() override;
};
