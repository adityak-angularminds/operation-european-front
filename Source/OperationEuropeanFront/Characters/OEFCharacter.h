#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "OEFCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UOEFCharacterMovementComponent;
class UOEFCombatComponent;
class UOEFHealthComponent;
class UOEFThirdPersonCameraComponent;

/**
 * Multiplayer-ready third-person-only soldier character for Operation: European Front.
 */
UCLASS()
class OPERATIONEUROPEANFRONT_API AOEFCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AOEFCharacter(const FObjectInitializer& ObjectInitializer);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;
	virtual void OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;

	UFUNCTION(BlueprintPure, Category = "OEF|Movement")
	bool IsSprinting() const { return bReplicatedSprinting && !bIsCrouched && !bReplicatedWalking; }

	UFUNCTION(BlueprintPure, Category = "OEF|Movement")
	bool IsWalkingTactical() const { return bReplicatedWalking; }

	UFUNCTION(BlueprintPure, Category = "OEF|Combat")
	bool IsAiming() const { return bReplicatedAiming; }

	UFUNCTION(BlueprintPure, Category = "OEF|Camera")
	UOEFThirdPersonCameraComponent* GetThirdPersonCamera() const { return ThirdPersonCamera; }

	UFUNCTION(BlueprintPure, Category = "OEF|Health")
	UOEFHealthComponent* GetHealthComponent() const { return HealthComponent; }

	UFUNCTION(BlueprintPure, Category = "OEF|Combat")
	UOEFCombatComponent* GetCombatComponent() const { return CombatComponent; }

	/** Mirrors server-authoritative compressed movement flags for simulated proxy replication. */
	void SyncReplicatedMovementFlags(bool bNewSprinting, bool bNewWalking, bool bNewAiming);

protected:
	virtual void BeginPlay() override;
	virtual void Destroyed() override;

	void InputMove(const FInputActionValue& Value);
	void InputMoveCompleted();
	void InputMoveGamepad(const FInputActionValue& Value);
	void InputMoveGamepadCompleted();
	void InputLook(const FInputActionValue& Value);
	void InputLookGamepad(const FInputActionValue& Value);
	void InputJumpStarted();
	void InputSprintStarted();
	void InputSprintCompleted();
	void InputWalkStarted();
	void InputWalkCompleted();
	void InputCrouchToggle();
	void InputAimStarted();
	void InputAimCompleted();
	void InputAimGamepad(const FInputActionValue& Value);
	void InputAimGamepadCompleted();
	void InputSwitchShoulder();
	void InputCameraZoom(const FInputActionValue& Value);
	void InputFire();
	void InputReload();
	void InputNextWeapon();
	void InputPrevWeapon();

	UFUNCTION()
	void HandleCharacterDeath(AController* VictimController, AController* KillerController);

	UFUNCTION()
	void OnRep_ReplicatedSprinting();

	UFUNCTION()
	void OnRep_ReplicatedWalking();

	UFUNCTION()
	void OnRep_ReplicatedAiming();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OEF|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OEF|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OEF|Camera")
	TObjectPtr<UOEFThirdPersonCameraComponent> ThirdPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OEF|Health")
	TObjectPtr<UOEFHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OEF|Combat")
	TObjectPtr<UOEFCombatComponent> CombatComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> MoveGamepadAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> LookGamepadAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> WalkAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> AimAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> AimGamepadAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input|Tuning", meta = (ClampMin = "10.0", ClampMax = "360.0"))
	float GamepadLookTurnRateDegPerSec = 120.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> SwitchShoulderAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> CameraZoomAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> FireAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> ReloadAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> NextWeaponAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OEF|Input")
	TObjectPtr<UInputAction> PrevWeaponAction;

	UPROPERTY(ReplicatedUsing = OnRep_ReplicatedSprinting, BlueprintReadOnly, Category = "OEF|Movement")
	bool bReplicatedSprinting = false;

	UPROPERTY(ReplicatedUsing = OnRep_ReplicatedWalking, BlueprintReadOnly, Category = "OEF|Movement")
	bool bReplicatedWalking = false;

	UPROPERTY(ReplicatedUsing = OnRep_ReplicatedAiming, BlueprintReadOnly, Category = "OEF|Combat")
	bool bReplicatedAiming = false;

private:
	UOEFCharacterMovementComponent* GetOEFMovement() const;
	bool IsDead() const;
	void ApplyMoveInput(const FVector2D& MovementVector);
	void UpdateMovingCameraState();
	void UpdateAimState();

	bool bMovingKBM = false;
	bool bMovingGamepad = false;
	bool bAimInputKBM = false;
	bool bAimInputGamepad = false;
};
