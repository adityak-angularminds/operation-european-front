#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Teams/OEFTypes.h"
#include "OEFAnimInstance.generated.h"

class AOEFCharacter;
class UOEFCharacterMovementComponent;

/**
 * Base C++ AnimInstance for Operation: European Front soldier characters.
 * Populates locomotion, crouch, sprint, aim offset, and air states for ABP_OEFCharacter.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API UOEFAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:
	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation")
	TObjectPtr<AOEFCharacter> OwningCharacter;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation")
	TObjectPtr<UOEFCharacterMovementComponent> MovementComponent;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation|Locomotion")
	float GroundSpeed = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation|Locomotion")
	float Direction = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation|Locomotion")
	bool bIsInAir = false;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation|Locomotion")
	bool bIsCrouching = false;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation|Locomotion")
	bool bIsSprinting = false;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation|Locomotion")
	bool bIsWalking = false;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation|Combat")
	bool bIsAiming = false;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation|Combat")
	float AimPitch = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation|Combat")
	float AimYaw = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "OEF|Animation|Locomotion")
	EOEFMovementState MovementState = EOEFMovementState::Idle;
};
