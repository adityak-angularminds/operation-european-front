#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Camera/CameraComponent.h"
#include "Characters/OEFCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/OEFCharacterMovementComponent.h"
#include "Components/OEFThirdPersonCameraComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/SpringArmComponent.h"

namespace OEFPhase3TestHelpers
{
	static constexpr uint32 TestFlags =
		EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter;

	static void StepCameraToSettle(UOEFThirdPersonCameraComponent* Cam, int32 MaxSteps = 200, float DeltaTime = 1.0f / 60.0f)
	{
		for (int32 Step = 0; Step < MaxSteps && Cam->IsComponentTickEnabled(); ++Step)
		{
			Cam->TickComponent(DeltaTime, LEVELTICK_All, nullptr);
		}
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FOEFPhase3MovementSpeedsTest,
	"OEF.Phase03.Movement.SpeedsAndCrouchHeight",
	OEFPhase3TestHelpers::TestFlags)

bool FOEFPhase3MovementSpeedsTest::RunTest(const FString& Parameters)
{
	UOEFCharacterMovementComponent* MoveComp = NewObject<UOEFCharacterMovementComponent>();
	TestNotNull(TEXT("Movement component created"), MoveComp);
	if (!MoveComp)
	{
		return false;
	}

	MoveComp->SetMovementMode(MOVE_Walking);
	TestEqual(TEXT("Default run speed is 420 cm/s"), MoveComp->GetMaxSpeed(), 420.0f);

	MoveComp->SetWalking(true);
	TestEqual(TEXT("Tactical walk speed is 220 cm/s"), MoveComp->GetMaxSpeed(), 220.0f);

	MoveComp->SetSprinting(true);
	TestEqual(TEXT("Walk overrides sprint speed (220 cm/s)"), MoveComp->GetMaxSpeed(), 220.0f);

	MoveComp->SetWalking(false);
	TestEqual(TEXT("Sprint speed is 620 cm/s"), MoveComp->GetMaxSpeed(), 620.0f);

	MoveComp->SetAiming(true);
	TestEqual(TEXT("Aim overrides sprint speed (260 cm/s)"), MoveComp->GetMaxSpeed(), 260.0f);
	TestFalse(TEXT("Aim disables OrientRotationToMovement"), MoveComp->bOrientRotationToMovement);
	TestTrue(TEXT("Aim enables UseControllerDesiredRotation"), MoveComp->bUseControllerDesiredRotation);

	MoveComp->SetAiming(false);
	TestTrue(TEXT("Clearing aim restores OrientRotationToMovement"), MoveComp->bOrientRotationToMovement);
	TestFalse(TEXT("Clearing aim disables UseControllerDesiredRotation"), MoveComp->bUseControllerDesiredRotation);

	TestEqual(TEXT("Crouched max speed is 200 cm/s"), MoveComp->MaxWalkSpeedCrouched, 200.0f);
	TestEqual(TEXT("Crouched half-height is 60 cm"), MoveComp->GetCrouchedHalfHeight(), 60.0f);
	TestTrue(TEXT("Can crouch enabled"), MoveComp->NavAgentProps.bCanCrouch);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FOEFPhase3SavedMoveFlagsTest,
	"OEF.Phase03.Movement.SavedMoveCompressedFlags",
	OEFPhase3TestHelpers::TestFlags)

bool FOEFPhase3SavedMoveFlagsTest::RunTest(const FString& Parameters)
{
	UOEFCharacterMovementComponent* MoveComp = NewObject<UOEFCharacterMovementComponent>();
	TestNotNull(TEXT("Movement component created"), MoveComp);
	if (!MoveComp)
	{
		return false;
	}

	MoveComp->SetMovementMode(MOVE_Walking);

	for (uint8 Mask = 0; Mask < 8; ++Mask)
	{
		const bool bSprint = (Mask & 0x1) != 0;
		const bool bWalk = (Mask & 0x2) != 0;
		const bool bAim = (Mask & 0x4) != 0;

		uint8 Flags = 0;
		if (bSprint)
		{
			Flags |= FSavedMove_Character::FLAG_Custom_0;
		}
		if (bWalk)
		{
			Flags |= FSavedMove_Character::FLAG_Custom_1;
		}
		if (bAim)
		{
			Flags |= FSavedMove_Character::FLAG_Custom_2;
		}

		MoveComp->UpdateFromCompressedFlags(Flags);

		TestEqual(TEXT("Decoded sprint flag"), MoveComp->IsSprinting(), bSprint);
		TestEqual(TEXT("Decoded walk flag"), MoveComp->IsWalkingTactical(), bWalk);
		TestEqual(TEXT("Decoded aim flag"), MoveComp->IsAiming(), bAim);
		TestEqual(TEXT("Rotation follows aim flag"), static_cast<bool>(MoveComp->bUseControllerDesiredRotation), bAim);
	}

	FNetworkPredictionData_Client_OEF* ClientData = static_cast<FNetworkPredictionData_Client_OEF*>(MoveComp->GetPredictionData_Client());
	TestNotNull(TEXT("Client prediction data allocated"), ClientData);
	if (ClientData)
	{
		const FSavedMovePtr MoveA = ClientData->AllocateNewMove();
		const FSavedMovePtr MoveB = ClientData->AllocateNewMove();
		TestTrue(TEXT("Allocated valid saved moves"), MoveA.IsValid() && MoveB.IsValid());
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FOEFPhase3CameraTest,
	"OEF.Phase03.Camera.DistanceShoulderAndFOV",
	OEFPhase3TestHelpers::TestFlags)

bool FOEFPhase3CameraTest::RunTest(const FString& Parameters)
{
	UWorld* TestWorld = UWorld::CreateWorld(EWorldType::Game, false);
	TestNotNull(TEXT("Transient test world created"), TestWorld);
	if (!TestWorld)
	{
		return false;
	}

	AActor* Owner = TestWorld->SpawnActor<AActor>();
	TestNotNull(TEXT("Owner actor spawned"), Owner);
	if (!Owner)
	{
		TestWorld->DestroyWorld(false);
		return false;
	}

	USpringArmComponent* Boom = NewObject<USpringArmComponent>(Owner, TEXT("TestBoom"));
	UCameraComponent* FollowCam = NewObject<UCameraComponent>(Owner, TEXT("TestFollowCam"));
	UOEFThirdPersonCameraComponent* TPCam = NewObject<UOEFThirdPersonCameraComponent>(Owner, TEXT("TestTPCam"));

	Owner->SetRootComponent(Boom);
	Boom->RegisterComponent();
	FollowCam->SetupAttachment(Boom, USpringArmComponent::SocketName);
	FollowCam->RegisterComponent();
	TPCam->RegisterComponent();

	TestNotNull(TEXT("SpringArm created"), Boom);
	TestNotNull(TEXT("FollowCamera created"), FollowCam);
	TestNotNull(TEXT("ThirdPersonCamera created"), TPCam);

	TPCam->InitializeCamera(Boom, FollowCam);

	TestEqual(TEXT("Initial arm length is 300 cm"), TPCam->GetTargetCameraDistance(), 300.0f);
	TestEqual(TEXT("Initial FOV is 85"), FollowCam->FieldOfView, 85.0f);
	TestTrue(TEXT("Camera collision enabled"), Boom->bDoCollisionTest);
	TestTrue(TEXT("Spring arm uses pawn control rotation"), Boom->bUsePawnControlRotation);
	TestTrue(TEXT("Starts on right shoulder"), TPCam->IsRightShoulder());
	TestFalse(TEXT("Interpolation tick starts disabled"), TPCam->IsComponentTickEnabled());

	TPCam->AdjustCameraDistance(100.0f);
	TestEqual(TEXT("Zoom-in clamps to 180 cm"), TPCam->GetTargetCameraDistance(), 180.0f);
	TestTrue(TEXT("Zoom activates interpolation tick"), TPCam->IsComponentTickEnabled());
	OEFPhase3TestHelpers::StepCameraToSettle(TPCam);
	TestFalse(TEXT("Tick auto-disables once settled"), TPCam->IsComponentTickEnabled());
	TestEqual(TEXT("Boom length settled at 180 cm"), Boom->TargetArmLength, 180.0f);

	TPCam->AdjustCameraDistance(-100.0f);
	TestEqual(TEXT("Zoom-out clamps to 420 cm"), TPCam->GetTargetCameraDistance(), 420.0f);
	OEFPhase3TestHelpers::StepCameraToSettle(TPCam);
	TestEqual(TEXT("Boom length settled at 420 cm"), Boom->TargetArmLength, 420.0f);

	TPCam->ToggleShoulder();
	TestFalse(TEXT("Toggled to left shoulder"), TPCam->IsRightShoulder());
	OEFPhase3TestHelpers::StepCameraToSettle(TPCam);
	TestEqual(TEXT("Left shoulder SocketOffset.Y is -55 cm"), Boom->SocketOffset.Y, -55.0);
	TestEqual(TEXT("SocketOffset.Z stays 0 (pitch-independent)"), Boom->SocketOffset.Z, 0.0);
	TestEqual(TEXT("Standing TargetOffset.Z is 65 cm"), Boom->TargetOffset.Z, 65.0);

	TPCam->SetAiming(true);
	OEFPhase3TestHelpers::StepCameraToSettle(TPCam);
	TestEqual(TEXT("ADS arm length is 165 cm"), Boom->TargetArmLength, 165.0f);
	TestEqual(TEXT("ADS FOV is 65"), FollowCam->FieldOfView, 65.0f);

	TPCam->SetAiming(false);
	TPCam->SetSprinting(true);
	OEFPhase3TestHelpers::StepCameraToSettle(TPCam);
	TestEqual(TEXT("Idle sprint keeps FOV at 85"), FollowCam->FieldOfView, 85.0f);

	TPCam->SetMoving(true);
	OEFPhase3TestHelpers::StepCameraToSettle(TPCam);
	TestEqual(TEXT("Moving sprint widens FOV to 92"), FollowCam->FieldOfView, 92.0f);

	TPCam->SetWalking(true);
	OEFPhase3TestHelpers::StepCameraToSettle(TPCam);
	TestEqual(TEXT("Walk overrides sprint FOV back to 85"), FollowCam->FieldOfView, 85.0f);

	TPCam->SetWalking(false);
	TPCam->SetCrouching(true);
	OEFPhase3TestHelpers::StepCameraToSettle(TPCam);
	TestEqual(TEXT("Crouch overrides sprint FOV back to 85"), FollowCam->FieldOfView, 85.0f);
	TestEqual(TEXT("Crouch TargetOffset.Z is 40 cm"), Boom->TargetOffset.Z, 40.0);
	TestEqual(TEXT("Crouch SocketOffset.Z remains 0"), Boom->SocketOffset.Z, 0.0);

	TestWorld->DestroyWorld(false);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FOEFPhase3CharacterCDOTest,
	"OEF.Phase03.Character.SubobjectsAndThirdPersonOnly",
	OEFPhase3TestHelpers::TestFlags)

bool FOEFPhase3CharacterCDOTest::RunTest(const FString& Parameters)
{
	const AOEFCharacter* CharCDO = GetDefault<AOEFCharacter>();
	TestNotNull(TEXT("AOEFCharacter CDO exists"), CharCDO);
	if (!CharCDO)
	{
		return false;
	}

	TestFalse(TEXT("Character actor tick is disabled"), CharCDO->PrimaryActorTick.bCanEverTick);
	TestFalse(TEXT("Pawn does not hard-lock controller yaw"), CharCDO->bUseControllerRotationYaw);
	TestNotNull(TEXT("ThirdPersonCamera component exists"), CharCDO->GetThirdPersonCamera());
	TestNotNull(TEXT("HealthComponent exists"), CharCDO->GetHealthComponent());
	TestNotNull(TEXT("CombatComponent exists"), CharCDO->GetCombatComponent());

	const UOEFCharacterMovementComponent* MoveComp = Cast<UOEFCharacterMovementComponent>(CharCDO->GetCharacterMovement());
	TestNotNull(TEXT("Uses UOEFCharacterMovementComponent"), MoveComp);

	const UCapsuleComponent* Capsule = CharCDO->GetCapsuleComponent();
	TestNotNull(TEXT("Capsule component exists"), Capsule);
	if (Capsule && MoveComp)
	{
		TestEqual(TEXT("Capsule radius is 42 cm"), Capsule->GetUnscaledCapsuleRadius(), 42.0f);
		TestEqual(TEXT("Capsule standing half-height is 96 cm"), Capsule->GetUnscaledCapsuleHalfHeight(), 96.0f);
		TestTrue(TEXT("Crouched half-height >= capsule radius"), MoveComp->GetCrouchedHalfHeight() >= Capsule->GetUnscaledCapsuleRadius());
	}

	for (const TCHAR* PropName : { TEXT("bReplicatedSprinting"), TEXT("bReplicatedWalking"), TEXT("bReplicatedAiming") })
	{
		const FProperty* Prop = AOEFCharacter::StaticClass()->FindPropertyByName(PropName);
		TestNotNull(FString::Printf(TEXT("Replicated property %s exists"), PropName), Prop);
		if (Prop)
		{
			TestTrue(FString::Printf(TEXT("%s has CPF_Net"), PropName), Prop->HasAnyPropertyFlags(CPF_Net));
			TestTrue(FString::Printf(TEXT("%s has RepNotify"), PropName), Prop->HasAnyPropertyFlags(CPF_RepNotify));
		}
	}

	for (const TCHAR* ActionProp : { TEXT("MoveAction"), TEXT("MoveGamepadAction"), TEXT("LookAction"), TEXT("LookGamepadAction"), TEXT("AimAction"), TEXT("AimGamepadAction") })
	{
		TestNotNull(FString::Printf(TEXT("InputAction property %s exists"), ActionProp), AOEFCharacter::StaticClass()->FindPropertyByName(ActionProp));
	}

	TestNull(TEXT("Legacy ServerSetSprinting RPC removed"), AOEFCharacter::StaticClass()->FindFunctionByName(TEXT("ServerSetSprinting")));
	TestNull(TEXT("Legacy ServerSetWalking RPC removed"), AOEFCharacter::StaticClass()->FindFunctionByName(TEXT("ServerSetWalking")));
	TestNull(TEXT("Legacy ServerSetAiming RPC removed"), AOEFCharacter::StaticClass()->FindFunctionByName(TEXT("ServerSetAiming")));

	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
