#include "Components/OEFThirdPersonCameraComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

UOEFThirdPersonCameraComponent::UOEFThirdPersonCameraComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UOEFThirdPersonCameraComponent::InitializeCamera(USpringArmComponent* InCameraBoom, UCameraComponent* InFollowCamera)
{
	CameraBoom = InCameraBoom;
	FollowCamera = InFollowCamera;
	DesiredArmLength = FMath::Clamp(DefaultArmLength, MinArmLength, MaxArmLength);

	if (CameraBoom)
	{
		CameraBoom->TargetArmLength = DesiredArmLength;
		CameraBoom->SocketOffset = FVector(0.0f, ShoulderHorizontalOffset, 0.0f);
		CameraBoom->TargetOffset = FVector(0.0f, 0.0f, StandingVerticalOffset);
		CameraBoom->bUsePawnControlRotation = true;
		CameraBoom->bDoCollisionTest = true;
		CameraBoom->ProbeSize = 12.0f;
		CameraBoom->ProbeChannel = ECC_Camera;
		CameraBoom->bEnableCameraLag = true;
		CameraBoom->CameraLagSpeed = 14.0f;
	}

	if (FollowCamera)
	{
		FollowCamera->SetFieldOfView(DefaultFOV);
	}
}

void UOEFThirdPersonCameraComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!CameraBoom || !FollowCamera)
	{
		SetComponentTickEnabled(false);
		return;
	}

	const float TargetArm = bIsAiming ? AimArmLength : DesiredArmLength;
	const float TargetY = (bRightShoulder ? 1.0f : -1.0f) * ShoulderHorizontalOffset;
	const float TargetZ = bIsCrouching ? CrouchingVerticalOffset : StandingVerticalOffset;
	const FVector TargetSocketOffset(0.0f, TargetY, 0.0f);
	const FVector TargetWorldOffset(0.0f, 0.0f, TargetZ);

	float TargetFOV = DefaultFOV;
	if (bIsAiming)
	{
		TargetFOV = AimFOV;
	}
	else if (bIsSprinting && !bIsCrouching && !bIsWalking && bIsMoving)
	{
		TargetFOV = SprintFOV;
	}

	CameraBoom->TargetArmLength = FMath::FInterpTo(CameraBoom->TargetArmLength, TargetArm, DeltaTime, InterpSpeed);
	CameraBoom->SocketOffset = FMath::VInterpTo(CameraBoom->SocketOffset, TargetSocketOffset, DeltaTime, InterpSpeed);
	CameraBoom->TargetOffset = FMath::VInterpTo(CameraBoom->TargetOffset, TargetWorldOffset, DeltaTime, InterpSpeed);
	FollowCamera->SetFieldOfView(FMath::FInterpTo(FollowCamera->FieldOfView, TargetFOV, DeltaTime, InterpSpeed));

	const bool bArmSettled = FMath::IsNearlyEqual(CameraBoom->TargetArmLength, TargetArm, 0.25f);
	const bool bSocketSettled = CameraBoom->SocketOffset.Equals(TargetSocketOffset, 0.25f);
	const bool bTargetSettled = CameraBoom->TargetOffset.Equals(TargetWorldOffset, 0.25f);
	const bool bFOVSettled = FMath::IsNearlyEqual(FollowCamera->FieldOfView, TargetFOV, 0.1f);

	if (bArmSettled && bSocketSettled && bTargetSettled && bFOVSettled)
	{
		CameraBoom->TargetArmLength = TargetArm;
		CameraBoom->SocketOffset = TargetSocketOffset;
		CameraBoom->TargetOffset = TargetWorldOffset;
		FollowCamera->SetFieldOfView(TargetFOV);
		SetComponentTickEnabled(false);
	}
}

void UOEFThirdPersonCameraComponent::AdjustCameraDistance(float ZoomDelta)
{
	if (FMath::IsNearlyZero(ZoomDelta))
	{
		return;
	}

	DesiredArmLength = FMath::Clamp(DesiredArmLength - (ZoomDelta * ZoomStep), MinArmLength, MaxArmLength);
	ActivateInterpolationTick();
}

void UOEFThirdPersonCameraComponent::ToggleShoulder()
{
	bRightShoulder = !bRightShoulder;
	ActivateInterpolationTick();
}

void UOEFThirdPersonCameraComponent::SetAiming(bool bNewAiming)
{
	if (bIsAiming != bNewAiming)
	{
		bIsAiming = bNewAiming;
		ActivateInterpolationTick();
	}
}

void UOEFThirdPersonCameraComponent::SetCrouching(bool bNewCrouching)
{
	if (bIsCrouching != bNewCrouching)
	{
		bIsCrouching = bNewCrouching;
		ActivateInterpolationTick();
	}
}

void UOEFThirdPersonCameraComponent::SetSprinting(bool bNewSprinting)
{
	if (bIsSprinting != bNewSprinting)
	{
		bIsSprinting = bNewSprinting;
		ActivateInterpolationTick();
	}
}

void UOEFThirdPersonCameraComponent::SetWalking(bool bNewWalking)
{
	if (bIsWalking != bNewWalking)
	{
		bIsWalking = bNewWalking;
		ActivateInterpolationTick();
	}
}

void UOEFThirdPersonCameraComponent::SetMoving(bool bNewMoving)
{
	if (bIsMoving != bNewMoving)
	{
		bIsMoving = bNewMoving;
		ActivateInterpolationTick();
	}
}

void UOEFThirdPersonCameraComponent::ActivateInterpolationTick()
{
	if (!IsComponentTickEnabled())
	{
		SetComponentTickEnabled(true);
	}
}
