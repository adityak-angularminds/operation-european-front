#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OEFThirdPersonCameraComponent.generated.h"

class USpringArmComponent;
class UCameraComponent;

/**
 * Modular third-person shoulder camera controller.
 * Manages adjustable camera distance, shoulder switching, ADS zoom,
 * crouch height offset, and smooth interpolation without wasting ticks when settled.
 */
UCLASS(ClassGroup=(OEF), meta=(BlueprintSpawnableComponent))
class OPERATIONEUROPEANFRONT_API UOEFThirdPersonCameraComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UOEFThirdPersonCameraComponent();

	void InitializeCamera(USpringArmComponent* InCameraBoom, UCameraComponent* InFollowCamera);

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "OEF|Camera")
	void AdjustCameraDistance(float ZoomDelta);

	UFUNCTION(BlueprintCallable, Category = "OEF|Camera")
	void ToggleShoulder();

	UFUNCTION(BlueprintCallable, Category = "OEF|Camera")
	void SetAiming(bool bNewAiming);

	UFUNCTION(BlueprintCallable, Category = "OEF|Camera")
	void SetCrouching(bool bNewCrouching);

	UFUNCTION(BlueprintCallable, Category = "OEF|Camera")
	void SetSprinting(bool bNewSprinting);

	UFUNCTION(BlueprintCallable, Category = "OEF|Camera")
	void SetWalking(bool bNewWalking);

	UFUNCTION(BlueprintCallable, Category = "OEF|Camera")
	void SetMoving(bool bNewMoving);

	UFUNCTION(BlueprintPure, Category = "OEF|Camera")
	bool IsRightShoulder() const { return bRightShoulder; }

	UFUNCTION(BlueprintPure, Category = "OEF|Camera")
	float GetTargetCameraDistance() const { return DesiredArmLength; }

	UFUNCTION(BlueprintPure, Category = "OEF|Camera")
	bool IsAiming() const { return bIsAiming; }

	UFUNCTION(BlueprintPure, Category = "OEF|Camera")
	bool IsCrouching() const { return bIsCrouching; }

	UFUNCTION(BlueprintPure, Category = "OEF|Camera")
	bool IsSprinting() const { return bIsSprinting; }

	UFUNCTION(BlueprintPure, Category = "OEF|Camera")
	bool IsWalking() const { return bIsWalking; }

	UFUNCTION(BlueprintPure, Category = "OEF|Camera")
	bool IsMoving() const { return bIsMoving; }

protected:
	void ActivateInterpolationTick();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|Distance")
	float DefaultArmLength = 300.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|Distance")
	float MinArmLength = 180.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|Distance")
	float MaxArmLength = 420.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|Distance")
	float AimArmLength = 165.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|Distance")
	float ZoomStep = 25.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|Shoulder")
	float ShoulderHorizontalOffset = 55.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|Shoulder")
	float StandingVerticalOffset = 65.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|Shoulder")
	float CrouchingVerticalOffset = 40.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|FOV")
	float DefaultFOV = 85.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|FOV")
	float AimFOV = 65.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|FOV")
	float SprintFOV = 92.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Camera|Smoothing")
	float InterpSpeed = 12.0f;

private:
	UPROPERTY()
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY()
	TObjectPtr<UCameraComponent> FollowCamera;

	float DesiredArmLength = 300.0f;
	bool bRightShoulder = true;
	bool bIsAiming = false;
	bool bIsCrouching = false;
	bool bIsSprinting = false;
	bool bIsWalking = false;
	bool bIsMoving = false;
};
