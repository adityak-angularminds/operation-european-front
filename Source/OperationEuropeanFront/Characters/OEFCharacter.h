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
	bool IsSprinting() const { return bReplicatedSprinting; }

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

protected:
	virtual void BeginPlay() override;
	virtual void Destroyed() override;

	void InputMove(const FInputActionValue& Value);
	void InputLook(const FInputActionValue& Value);
	void InputSprintStarted();
	void InputSprintCompleted();
	void InputWalkStarted();
	void InputWalkCompleted();
	void InputCrouchToggle();
	void InputAimStarted();
	void InputAimCompleted();
	void InputSwitchShoulder();
	void InputCameraZoom(const FInputActionValue& Value);
	void InputFire();
	void InputReload();
	void InputNextWeapon();
	void InputPrevWeapon();

	UFUNCTION()
	void HandleCharacterDeath(AController* VictimController, AController* KillerController);

	UFUNCTION(Server, Reliable)
	void ServerSetSprinting(bool bNewSprinting);

	UFUNCTION(Server, Reliable)
	void ServerSetWalking(bool bNewWalking);

	UFUNCTION(Server, Reliable)
	void ServerSetAiming(bool bNewAiming);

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
	TObjectPtr<UInputAction> LookAction;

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

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Movement")
	bool bReplicatedSprinting = false;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "OEF|Movement")
	bool bReplicatedWalking = false;

	UPROPERTY(ReplicatedUsing = OnRep_ReplicatedAiming, BlueprintReadOnly, Category = "OEF|Combat")
	bool bReplicatedAiming = false;

private:
	UOEFCharacterMovementComponent* GetOEFMovement() const;
};
