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
	}
	if (LookAction)
	{
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::InputLook);
	}
	if (JumpAction)
	{
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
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

void AOEFCharacter::InputMove(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	if (!Controller || MovementVector.IsNearlyZero())
	{
		return;
	}

	if (const AOEFPlayerController* OEFPC = Cast<AOEFPlayerController>(Controller))
	{
		const FOEFControllerSettings& Settings = OEFPC->GetControllerSettings();
		if (MovementVector.Size() < Settings.LeftStickDeadzone)
		{
			return;
		}
		MovementVector *= Settings.MovementSensitivity;
	}

	const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, MovementVector.Y);
	AddMovementInput(RightDirection, MovementVector.X);
}

void AOEFCharacter::InputLook(const FInputActionValue& Value)
{
	const FVector2D LookVector = Value.Get<FVector2D>();
	if (!Controller)
	{
		return;
	}

	float HorizSens = 1.0f;
	float VertSens = 1.0f;
	float InvertScale = 1.0f;
	if (const AOEFPlayerController* OEFPC = Cast<AOEFPlayerController>(Controller))
	{
		const FOEFControllerSettings& Settings = OEFPC->GetControllerSettings();
		const bool bLikelyGamepad = OEFPC->IsInputKeyDown(EKeys::Gamepad_RightX) || OEFPC->IsInputKeyDown(EKeys::Gamepad_RightY);
		if (bLikelyGamepad && LookVector.Size() < Settings.RightStickDeadzone)
		{
			return;
		}

		const float AimScale = IsAiming() ? Settings.AimSensitivityMultiplier : 1.0f;
		HorizSens = (bLikelyGamepad ? Settings.HorizontalSensitivity : OEFPC->GetLookSensitivity()) * AimScale;
		VertSens = (bLikelyGamepad ? Settings.VerticalSensitivity : OEFPC->GetLookSensitivity()) * AimScale;
		InvertScale = Settings.bInvertYAxis ? -1.0f : 1.0f;
	}

	AddControllerYawInput(LookVector.X * HorizSens);
	AddControllerPitchInput(LookVector.Y * VertSens * InvertScale);
}

void AOEFCharacter::InputSprintStarted()
{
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
	if (!HasAuthority())
	{
		ServerSetSprinting(true);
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
	if (!HasAuthority())
	{
		ServerSetSprinting(false);
	}
}

void AOEFCharacter::InputWalkStarted()
{
	bReplicatedWalking = true;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetWalking(true);
	}
	if (!HasAuthority())
	{
		ServerSetWalking(true);
	}
}

void AOEFCharacter::InputWalkCompleted()
{
	bReplicatedWalking = false;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetWalking(false);
	}
	if (!HasAuthority())
	{
		ServerSetWalking(false);
	}
}

void AOEFCharacter::InputCrouchToggle()
{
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
	bReplicatedAiming = true;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetAiming(true);
	}
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetAiming(true);
	}
	if (!HasAuthority())
	{
		ServerSetAiming(true);
	}
}

void AOEFCharacter::InputAimCompleted()
{
	bReplicatedAiming = false;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetAiming(false);
	}
	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetAiming(false);
	}
	if (!HasAuthority())
	{
		ServerSetAiming(false);
	}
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
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->DisableMovement();
		MoveComp->StopMovementImmediately();
	}
	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	if (USkeletalMeshComponent* MeshComp = GetMesh())
	{
		MeshComp->SetSimulatePhysics(true);
		MeshComp->SetCollisionProfileName(TEXT("Ragdoll"));
	}

	if (HasAuthority())
	{
		if (AOEFMatchGameModeBase* MatchGM = GetWorld() ? GetWorld()->GetAuthGameMode<AOEFMatchGameModeBase>() : nullptr)
		{
			MatchGM->NotifyPlayerKilled(VictimController ? VictimController : GetController(), KillerController);
		}
	}
}

void AOEFCharacter::ServerSetSprinting_Implementation(bool bNewSprinting)
{
	bReplicatedSprinting = bNewSprinting;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetSprinting(bNewSprinting);
	}
}

void AOEFCharacter::ServerSetWalking_Implementation(bool bNewWalking)
{
	bReplicatedWalking = bNewWalking;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetWalking(bNewWalking);
	}
}

void AOEFCharacter::ServerSetAiming_Implementation(bool bNewAiming)
{
	bReplicatedAiming = bNewAiming;
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetAiming(bNewAiming);
	}
}

void AOEFCharacter::OnRep_ReplicatedAiming()
{
	if (UOEFCharacterMovementComponent* MoveComp = GetOEFMovement())
	{
		MoveComp->SetAiming(bReplicatedAiming);
	}
}
