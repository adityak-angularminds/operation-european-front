#include "Characters/OEFAnimInstance.h"
#include "Characters/OEFCharacter.h"
#include "Components/OEFCharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"

void UOEFAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	OwningCharacter = Cast<AOEFCharacter>(TryGetPawnOwner());
	if (OwningCharacter)
	{
		MovementComponent = Cast<UOEFCharacterMovementComponent>(OwningCharacter->GetCharacterMovement());
	}
}

void UOEFAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!OwningCharacter)
	{
		OwningCharacter = Cast<AOEFCharacter>(TryGetPawnOwner());
		if (OwningCharacter)
		{
			MovementComponent = Cast<UOEFCharacterMovementComponent>(OwningCharacter->GetCharacterMovement());
		}
	}

	if (!OwningCharacter || !MovementComponent)
	{
		return;
	}

	const FVector Velocity = OwningCharacter->GetVelocity();
	const FVector LateralVelocity(Velocity.X, Velocity.Y, 0.0f);
	GroundSpeed = LateralVelocity.Size();
	Direction = UKismetAnimationLibrary::CalculateDirection(LateralVelocity, OwningCharacter->GetActorRotation());

	bIsInAir = MovementComponent->IsFalling();
	bIsCrouching = OwningCharacter->bIsCrouched;
	bIsSprinting = OwningCharacter->IsSprinting();
	bIsWalking = OwningCharacter->IsWalkingTactical();
	bIsAiming = OwningCharacter->IsAiming();

	const FRotator AimDelta = (OwningCharacter->GetBaseAimRotation() - OwningCharacter->GetActorRotation()).GetNormalized();
	AimPitch = FMath::ClampAngle(AimDelta.Pitch, -90.0f, 90.0f);
	AimYaw = FMath::ClampAngle(AimDelta.Yaw, -90.0f, 90.0f);

	if (bIsInAir)
	{
		MovementState = EOEFMovementState::InAir;
	}
	else if (bIsCrouching)
	{
		MovementState = EOEFMovementState::Crouching;
	}
	else if (GroundSpeed < 10.0f)
	{
		MovementState = EOEFMovementState::Idle;
	}
	else if (bIsSprinting)
	{
		MovementState = EOEFMovementState::Sprinting;
	}
	else if (bIsWalking)
	{
		MovementState = EOEFMovementState::Walking;
	}
	else
	{
		MovementState = EOEFMovementState::Running;
	}
}
