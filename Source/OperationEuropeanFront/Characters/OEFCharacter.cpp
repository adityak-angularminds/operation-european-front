#include "Characters/OEFCharacter.h"
#include "Characters/OEFPlayerController.h"
#include "Components/OEFCharacterMovementComponent.h"
#include "Components/OEFCombatComponent.h"
#include "Components/OEFHealthComponent.h"
#include "Components/OEFThirdPersonCameraComponent.h"
#include "GameModes/OEFMatchGameModeBase.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Net/UnrealNetwork.h"

AOEFCharacter::AOEFCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UOEFCharacterMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	PrimaryActorTick.bCanEverTick = false;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	ThirdPersonCamera = CreateDefaultSubobject<UOEFThirdPersonCameraComponent>(TEXT("ThirdPersonCamera"));
	HealthComponent = CreateDefaultSubobject<UOEFHealthComponent>(TEXT("HealthComponent"));
	CombatComponent = CreateDefaultSubobject<UOEFCombatComponent>(TEXT("CombatComponent"));
}

void AOEFCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->InitializeCamera(CameraBoom, FollowCamera);
	}
	if (HealthComponent)
	{
		HealthComponent->OnDeath.AddDynamic(this, &ThisClass::HandleCharacterDeath);
	}
}

void AOEFCharacter::Destroyed()
{
	if (CombatComponent)
	{
		CombatComponent->CleanupWeapons();
	}
	Super::Destroyed();
}

void AOEFCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(AOEFCharacter, bReplicatedSprinting, COND_SkipOwner);
	DOREPLIFETIME_CONDITION(AOEFCharacter, bReplicatedWalking, COND_SkipOwner);
	DOREPLIFETIME_CONDITION(AOEFCharacter, bReplicatedAiming, COND_SkipOwner);
}

void AOEFCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput)
	{
		return;
	}

	if (MoveAction)
	{
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::InputMove);
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Completed, this, &ThisClass::InputMoveCompleted);
	}
	if (MoveGamepadAction)
	{
		EnhancedInput->BindAction(MoveGamepadAction, ETriggerEvent::Triggered, this, &ThisClass::InputMoveGamepad);
		EnhancedInput->BindAction(MoveGamepadAction, ETriggerEvent::Completed, this, &ThisClass::InputMoveGamepadCompleted);
	}
	if (LookAction)
	{
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::InputLook);
	}
	if (LookGamepadAction)
	{
		EnhancedInput->BindAction(LookGamepadAction, ETriggerEvent::Triggered, this, &ThisClass::InputLookGamepad);
	}
	if (JumpAction)
	{
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::InputJumpStarted);
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	}
	if (SprintAction)
	{
		EnhancedInput->BindAction(SprintAction, ETriggerEvent::Started, this, &ThisClass::InputSprintStarted);
		EnhancedInput->BindAction(SprintAction, ETriggerEvent::Completed, this, &ThisClass::InputSprintCompleted);
	}
	if (WalkAction)
	{
		EnhancedInput->BindAction(WalkAction, ETriggerEvent::Started, this, &ThisClass::InputWalkStarted);
		EnhancedInput->BindAction(WalkAction, ETriggerEvent::Completed, this, &ThisClass::InputWalkCompleted);
	}
	if (CrouchAction)
	{
		EnhancedInput->BindAction(CrouchAction, ETriggerEvent::Started, this, &ThisClass::InputCrouchToggle);
	}
	if (AimAction)
	{
		EnhancedInput->BindAction(AimAction, ETriggerEvent::Started, this, &ThisClass::InputAimStarted);
		EnhancedInput->BindAction(AimAction, ETriggerEvent::Completed, this, &ThisClass::InputAimCompleted);
	}
	if (AimGamepadAction)
	{
		EnhancedInput->BindAction(AimGamepadAction, ETriggerEvent::Triggered, this, &ThisClass::InputAimGamepad);
		EnhancedInput->BindAction(AimGamepadAction, ETriggerEvent::Completed, this, &ThisClass::InputAimGamepadCompleted);
	}
	if (SwitchShoulderAction)
	{
		EnhancedInput->BindAction(SwitchShoulderAction, ETriggerEvent::Started, this, &ThisClass::InputSwitchShoulder);
	}
	if (CameraZoomAction)
	{
		EnhancedInput->BindAction(CameraZoomAction, ETriggerEvent::Triggered, this, &ThisClass::InputCameraZoom);
	}
	if (FireAction)
	{
		EnhancedInput->BindAction(FireAction, ETriggerEvent::Started, this, &ThisClass::InputFire);
	}
	if (ReloadAction)
	{
		EnhancedInput->BindAction(ReloadAction, ETriggerEvent::Started, this, &ThisClass::InputReload);
	}
	if (NextWeaponAction)
	{
		EnhancedInput->BindAction(NextWeaponAction, ETriggerEvent::Started, this, &ThisClass::InputNextWeapon);
	}
	if (PrevWeaponAction)
	{
		EnhancedInput->BindAction(PrevWeaponAction, ETriggerEvent::Started, this, &ThisClass::InputPrevWeapon);
	}
}

void AOEFCharacter::OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust)
{
	Super::OnStartCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetCrouching(true);
	}
}

void AOEFCharacter::OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust)
{
	Super::OnEndCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetCrouching(false);
	}
}

UOEFCharacterMovementComponent* AOEFCharacter::GetOEFMovement() const
{
	return Cast<UOEFCharacterMovementComponent>(GetCharacterMovement());
}

bool AOEFCharacter::IsDead() const
{
	return HealthComponent && HealthComponent->IsDead();
}

void AOEFCharacter::SyncReplicatedMovementFlags(bool bNewSprinting, bool bNewWalking, bool bNewAiming)
{
	if (!HasAuthority())
	{
		return;
	}

	bReplicatedSprinting = bNewSprinting;
	bReplicatedWalking = bNewWalking;
	bReplicatedAiming = bNewAiming;
}

void AOEFCharacter::ApplyMoveInput(const FVector2D& MovementVector)
{
	const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, MovementVector.Y);
	AddMovementInput(RightDirection, MovementVector.X);
}

void AOEFCharacter::UpdateMovingCameraState()
{
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetMoving(bMovingKBM || bMovingGamepad);
	}
}

void AOEFCharacter::UpdateAimState()
{
	const bool bNewAiming = !IsDead() && (bAimInputKBM || bAimInputGamepad);
	if (bReplicatedAiming == bNewAiming)
	{
		return;
	}

	bReplicatedAiming = bNewAiming;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetAiming(bNewAiming);
	}
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetAiming(bNewAiming);
	}
}

void AOEFCharacter::InputMove(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (!Controller || IsDead() || MovementVector.IsNearlyZero())
	{
		bMovingKBM = false;
		UpdateMovingCameraState();
		return;
	}

	bMovingKBM = true;
	UpdateMovingCameraState();
	ApplyMoveInput(MovementVector);
}

void AOEFCharacter::InputMoveCompleted()
{
	bMovingKBM = false;
	UpdateMovingCameraState();
}

void AOEFCharacter::InputMoveGamepad(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	if (!Controller || IsDead())
	{
		bMovingGamepad = false;
		UpdateMovingCameraState();
		return;
	}

	if (const AOEFPlayerController* OEFPC = Cast<AOEFPlayerController>(Controller))
	{
		const FOEFControllerSettings& Settings = OEFPC->GetControllerSettings();
		if (MovementVector.Size() < Settings.LeftStickDeadzone)
		{
			bMovingGamepad = false;
			UpdateMovingCameraState();
			return;
		}
		MovementVector *= Settings.MovementSensitivity;
	}
	else if (MovementVector.IsNearlyZero())
	{
		bMovingGamepad = false;
		UpdateMovingCameraState();
		return;
	}

	bMovingGamepad = true;
	UpdateMovingCameraState();
	ApplyMoveInput(MovementVector);
}

void AOEFCharacter::InputMoveGamepadCompleted()
{
	bMovingGamepad = false;
	UpdateMovingCameraState();
}

void AOEFCharacter::InputLook(const FInputActionValue& Value)
{
	const FVector2D LookVector = Value.Get<FVector2D>();
	if (!Controller || LookVector.IsNearlyZero())
	{
		return;
	}

	float Sens = 1.0f;
	float InvertScale = 1.0f;
	if (const AOEFPlayerController* OEFPC = Cast<AOEFPlayerController>(Controller))
	{
		const FOEFControllerSettings& Settings = OEFPC->GetControllerSettings();
		const float AimScale = IsAiming() ? Settings.AimSensitivityMultiplier : 1.0f;
		Sens = OEFPC->GetLookSensitivity() * AimScale;
		InvertScale = Settings.bInvertYAxis ? -1.0f : 1.0f;
	}

	AddControllerYawInput(LookVector.X * Sens);
	AddControllerPitchInput(LookVector.Y * Sens * InvertScale);
}

void AOEFCharacter::InputLookGamepad(const FInputActionValue& Value)
{
	const FVector2D LookVector = Value.Get<FVector2D>();
	const UWorld* World = GetWorld();
	if (!Controller || !World)
	{
		return;
	}

	float HorizSens = 1.0f;
	float VertSens = 1.0f;
	float InvertScale = 1.0f;
	if (const AOEFPlayerController* OEFPC = Cast<AOEFPlayerController>(Controller))
	{
		const FOEFControllerSettings& Settings = OEFPC->GetControllerSettings();
		if (LookVector.Size() < Settings.RightStickDeadzone)
		{
			return;
		}

		const float AimScale = IsAiming() ? Settings.AimSensitivityMultiplier : 1.0f;
		HorizSens = Settings.HorizontalSensitivity * AimScale;
		VertSens = Settings.VerticalSensitivity * AimScale;
		InvertScale = Settings.bInvertYAxis ? -1.0f : 1.0f;
	}
	else if (LookVector.IsNearlyZero())
	{
		return;
	}

	const float DeltaRate = GamepadLookTurnRateDegPerSec * World->GetDeltaSeconds();
	AddControllerYawInput(LookVector.X * HorizSens * DeltaRate);
	AddControllerPitchInput(LookVector.Y * VertSens * InvertScale * DeltaRate);
}

void AOEFCharacter::InputJumpStarted()
{
	if (IsDead())
	{
		return;
	}
	if (bIsCrouched)
	{
		UnCrouch();
		return;
	}
	Jump();
}

void AOEFCharacter::InputSprintStarted()
{
	if (IsDead())
	{
		return;
	}
	if (bIsCrouched)
	{
		UnCrouch();
	}

	bReplicatedSprinting = true;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetSprinting(true);
	}
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetSprinting(true);
	}
}

void AOEFCharacter::InputSprintCompleted()
{
	bReplicatedSprinting = false;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetSprinting(false);
	}
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetSprinting(false);
	}
}

void AOEFCharacter::InputWalkStarted()
{
	if (IsDead())
	{
		return;
	}

	bReplicatedWalking = true;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetWalking(true);
	}
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetWalking(true);
	}
}

void AOEFCharacter::InputWalkCompleted()
{
	bReplicatedWalking = false;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetWalking(false);
	}
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetWalking(false);
	}
}

void AOEFCharacter::InputCrouchToggle()
{
	if (IsDead())
	{
		return;
	}

	if (bIsCrouched)
	{
		UnCrouch();
	}
	else
	{
		if (bReplicatedSprinting)
		{
			InputSprintCompleted();
		}
		Crouch();
	}
}

void AOEFCharacter::InputAimStarted()
{
	if (IsDead())
	{
		return;
	}

	bAimInputKBM = true;
	UpdateAimState();
}

void AOEFCharacter::InputAimCompleted()
{
	bAimInputKBM = false;
	UpdateAimState();
}

void AOEFCharacter::InputAimGamepad(const FInputActionValue& Value)
{
	if (IsDead())
	{
		bAimInputGamepad = false;
		UpdateAimState();
		return;
	}

	float TriggerDeadzone = 0.1f;
	if (const AOEFPlayerController* OEFPC = Cast<AOEFPlayerController>(Controller))
	{
		TriggerDeadzone = OEFPC->GetControllerSettings().TriggerDeadzone;
	}

	bAimInputGamepad = Value.Get<float>() > TriggerDeadzone;
	UpdateAimState();
}

void AOEFCharacter::InputAimGamepadCompleted()
{
	bAimInputGamepad = false;
	UpdateAimState();
}

void AOEFCharacter::InputSwitchShoulder()
{
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->ToggleShoulder();
	}
}

void AOEFCharacter::InputCameraZoom(const FInputActionValue& Value)
{
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->AdjustCameraDistance(Value.Get<float>());
	}
}

void AOEFCharacter::InputFire()
{
	if (CombatComponent)
	{
		CombatComponent->FireWeapon();
	}
}

void AOEFCharacter::InputReload()
{
	if (CombatComponent)
	{
		CombatComponent->ReloadWeapon();
	}
}

void AOEFCharacter::InputNextWeapon()
{
	if (CombatComponent)
	{
		CombatComponent->SwitchToNextWeapon();
	}
}

void AOEFCharacter::InputPrevWeapon()
{
	if (CombatComponent)
	{
		CombatComponent->SwitchToPreviousWeapon();
	}
}

void AOEFCharacter::HandleCharacterDeath(AController* VictimController, AController* KillerController)
{
	bReplicatedSprinting = false;
	bReplicatedWalking = false;
	bReplicatedAiming = false;
	bMovingKBM = false;
	bMovingGamepad = false;
	bAimInputKBM = false;
	bAimInputGamepad = false;

	if (bIsCrouched)
	{
		UnCrouch();
	}

	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->bWantsToCrouch = false;
		MoveComp->SetSprinting(false);
		MoveComp->SetWalking(false);
		MoveComp->SetAiming(false);
		MoveComp->DisableMovement();
		MoveComp->StopMovementImmediately();
	}
	else if (UCharacterMovementComponent* CharMoveComp = GetCharacterMovement())
	{
		CharMoveComp->bWantsToCrouch = false;
		CharMoveComp->DisableMovement();
		CharMoveComp->StopMovementImmediately();
	}
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetAiming(false);
		ThirdPersonCamera->SetSprinting(false);
		ThirdPersonCamera->SetWalking(false);
		ThirdPersonCamera->SetCrouching(false);
		ThirdPersonCamera->SetMoving(false);
	}
	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	if (USkeletalMeshComponent* MeshComp = GetMesh())
	{
		if (!IsRunningDedicatedServer() && MeshComp->GetPhysicsAsset())
		{
			MeshComp->SetSimulatePhysics(true);
			MeshComp->SetCollisionProfileName(TEXT("Ragdoll"));
		}
	}

	if (HasAuthority())
	{
		if (AOEFMatchGameModeBase* MatchGM = GetWorld() ? GetWorld()->GetAuthGameMode<AOEFMatchGameModeBase>() : nullptr)
		{
			MatchGM->NotifyPlayerKilled(VictimController ? VictimController : GetController(), KillerController);
		}
	}
}

void AOEFCharacter::OnRep_ReplicatedSprinting()
{
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetSprinting(bReplicatedSprinting);
	}
}

void AOEFCharacter::OnRep_ReplicatedWalking()
{
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetWalking(bReplicatedWalking);
	}
}

void AOEFCharacter::OnRep_ReplicatedAiming()
{
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetAiming(bReplicatedAiming);
	}
}
