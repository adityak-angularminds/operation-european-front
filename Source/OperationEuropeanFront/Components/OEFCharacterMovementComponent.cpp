#include "Components/OEFCharacterMovementComponent.h"
#include "Characters/OEFCharacter.h"
#include "GameFramework/Character.h"

UOEFCharacterMovementComponent::UOEFCharacterMovementComponent()
{
	bWantsToSprint = false;
	bWantsToWalk = false;
	bIsAiming = false;

	NavAgentProps.bCanCrouch = true;
	bCanWalkOffLedgesWhenCrouching = true;
	SetCrouchedHalfHeight(60.0f);

	MaxWalkSpeed = RunSpeed;
	MaxWalkSpeedCrouched = 200.0f;
	JumpZVelocity = 450.0f;
	AirControl = 0.25f;

	BrakingDecelerationWalking = 1400.0f;
	GroundFriction = 8.0f;

	bOrientRotationToMovement = true;
	bUseControllerDesiredRotation = false;
	RotationRate = FreeRotationRate;
}

float UOEFCharacterMovementComponent::GetMaxSpeed() const
{
	if (MovementMode == MOVE_Walking || MovementMode == MOVE_NavWalking)
	{
		if (IsCrouching())
		{
			return MaxWalkSpeedCrouched;
		}
		if (bIsAiming)
		{
			return AimSpeed;
		}
		if (bWantsToSprint && !bWantsToWalk)
		{
			return SprintSpeed;
		}
		if (bWantsToWalk)
		{
			return WalkSpeed;
		}
		return RunSpeed;
	}

	return Super::GetMaxSpeed();
}

void UOEFCharacterMovementComponent::SetSprinting(bool bNewSprinting)
{
	bWantsToSprint = bNewSprinting;
}

void UOEFCharacterMovementComponent::SetWalking(bool bNewWalking)
{
	bWantsToWalk = bNewWalking;
}

void UOEFCharacterMovementComponent::SetAiming(bool bNewAiming)
{
	bIsAiming = bNewAiming;
	bOrientRotationToMovement = !bIsAiming;
	bUseControllerDesiredRotation = bIsAiming;
	RotationRate = bIsAiming ? AimRotationRate : FreeRotationRate;
}

void UOEFCharacterMovementComponent::UpdateFromCompressedFlags(uint8 Flags)
{
	Super::UpdateFromCompressedFlags(Flags);

	bWantsToSprint = (Flags & FSavedMove_Character::FLAG_Custom_0) != 0;
	bWantsToWalk = (Flags & FSavedMove_Character::FLAG_Custom_1) != 0;
	const bool bNewAiming = (Flags & FSavedMove_Character::FLAG_Custom_2) != 0;
	if (bNewAiming != bIsAiming)
	{
		SetAiming(bNewAiming);
	}

	if (AOEFCharacter* OEFChar = Cast<AOEFCharacter>(CharacterOwner))
	{
		if (OEFChar->HasAuthority())
		{
			OEFChar->SyncReplicatedMovementFlags(bWantsToSprint != 0, bWantsToWalk != 0, bIsAiming != 0);
		}
	}
}

FNetworkPredictionData_Client* UOEFCharacterMovementComponent::GetPredictionData_Client() const
{
	if (ClientPredictionData == nullptr)
	{
		UOEFCharacterMovementComponent* MutableThis = const_cast<UOEFCharacterMovementComponent*>(this);
		MutableThis->ClientPredictionData = new FNetworkPredictionData_Client_OEF(*this);
	}

	return ClientPredictionData;
}

void FSavedMove_OEF::Clear()
{
	Super::Clear();
	bSavedWantsToSprint = false;
	bSavedWantsToWalk = false;
	bSavedIsAiming = false;
}

uint8 FSavedMove_OEF::GetCompressedFlags() const
{
	uint8 Result = Super::GetCompressedFlags();

	if (bSavedWantsToSprint)
	{
		Result |= FLAG_Custom_0;
	}
	if (bSavedWantsToWalk)
	{
		Result |= FLAG_Custom_1;
	}
	if (bSavedIsAiming)
	{
		Result |= FLAG_Custom_2;
	}

	return Result;
}

bool FSavedMove_OEF::CanCombineWith(const FSavedMovePtr& NewMove, ACharacter* InCharacter, float MaxDelta) const
{
	const FSavedMove_OEF* NewOEFMove = static_cast<const FSavedMove_OEF*>(NewMove.Get());
	if (bSavedWantsToSprint != NewOEFMove->bSavedWantsToSprint
		|| bSavedWantsToWalk != NewOEFMove->bSavedWantsToWalk
		|| bSavedIsAiming != NewOEFMove->bSavedIsAiming)
	{
		return false;
	}

	return Super::CanCombineWith(NewMove, InCharacter, MaxDelta);
}

void FSavedMove_OEF::SetMoveFor(ACharacter* C, float InDeltaTime, FVector const& NewAccel, FNetworkPredictionData_Client_Character& ClientData)
{
	Super::SetMoveFor(C, InDeltaTime, NewAccel, ClientData);

	if (const UOEFCharacterMovementComponent* MoveComp = Cast<UOEFCharacterMovementComponent>(C ? C->GetCharacterMovement() : nullptr))
	{
		bSavedWantsToSprint = MoveComp->bWantsToSprint;
		bSavedWantsToWalk = MoveComp->bWantsToWalk;
		bSavedIsAiming = MoveComp->bIsAiming;
	}
}

void FSavedMove_OEF::PrepMoveFor(ACharacter* C)
{
	Super::PrepMoveFor(C);

	if (UOEFCharacterMovementComponent* MoveComp = Cast<UOEFCharacterMovementComponent>(C ? C->GetCharacterMovement() : nullptr))
	{
		MoveComp->bWantsToSprint = bSavedWantsToSprint;
		MoveComp->bWantsToWalk = bSavedWantsToWalk;
		MoveComp->SetAiming(bSavedIsAiming);
	}
}

FNetworkPredictionData_Client_OEF::FNetworkPredictionData_Client_OEF(const UCharacterMovementComponent& ClientMovement)
	: Super(ClientMovement)
{
}

FSavedMovePtr FNetworkPredictionData_Client_OEF::AllocateNewMove()
{
	return MakeShared<FSavedMove_OEF>();
}
