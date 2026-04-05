// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "InputActionValue.h"
#include "PlayerMoveState.h"

#include "StateMachine/PlayerStateMachine.h"
#include "States/IdleState.h"
#include "States/WalkState.h"
#include "States/SprintState.h"
#include "States/CrouchState.h"
#include "States/JumpState.h"
#include "States/FallState.h"
#include "States/CoverState.h"
#include "States/LedgeGrabState.h"


#include "PlayerCharacter.generated.h"


class USpringArmComponent;
class UCameraComponent;

class UInputMappingContext;
class UInputAction;

class UPlayerStateMachine;
class UPlayerStateBase;

//class UStandState;
class UIdleState;
class UWalkState;
class USprintState;
class UCrouchState;
class UJumpState;
class UFallState;
class UCoverState;
class ULedgeGrabState;

UCLASS()
class PROJECT_S_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USpringArmComponent* SpringArmComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCameraComponent* CameraComponent;

public:
	// Sets default values for this character's properties
	APlayerCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputMappingContext> InputMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputAction> IA_Move;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputAction> IA_Sprint;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputAction> IA_Look;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputAction> IA_Jump;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputAction> IA_Crouch;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputAction> IA_Cover;

	UFUNCTION()
	void OnLook(const FInputActionValue& Value);

	UFUNCTION()
	void OnMove(const FInputActionValue& Value);

	UFUNCTION()
	void OnMoveEnd(const FInputActionValue& Value);

	UFUNCTION()
	void OnSprintStarted(const FInputActionValue& Value);

	UFUNCTION()
	void OnSprintStopped(const FInputActionValue& Value);

	UFUNCTION()
	void OnJumpStart(const FInputActionValue& Value);

	UFUNCTION()
	void OnJumpStop(const FInputActionValue& Value);

	UFUNCTION()
	void OnCrouchStart(const FInputActionValue& Value);

	UFUNCTION()
	void OnCrouchStop(const FInputActionValue& Value);

	UFUNCTION()
	void OnCoverPressed(const FInputActionValue& Value);

	UFUNCTION()
	void OnCoverReleased(const FInputActionValue& Value);
	

public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Player State")
	EPlayerState CurrentPlayerState = EPlayerState::Idle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State Machine")
	TObjectPtr<UPlayerStateMachine> StateMachine;

	UPROPERTY(VisibleAnywhere, Category = "State Machine")
	TObjectPtr<UIdleState> IdleState;

	UPROPERTY(VisibleAnywhere, Category = "State Machine")
	TObjectPtr<UWalkState> WalkState;

	UPROPERTY(VisibleAnywhere, Category = "State Machine")
	TObjectPtr<USprintState> SprintState;

	UPROPERTY(VisibleAnywhere, Category = "State Machine")
	TObjectPtr<UCrouchState> CrouchState;

	UPROPERTY(VisibleAnywhere, Category = "State Machine")
	TObjectPtr<UJumpState> JumpState;

	UPROPERTY(VisibleAnywhere, Category = "State Machine")
	TObjectPtr<UFallState> FallState;

	UPROPERTY(VisibleAnywhere, Category = "State Machine")
	TObjectPtr<UCoverState> CoverState;

	UPROPERTY(VisibleAnywhere, Category = "State Machine")
	TObjectPtr<ULedgeGrabState> LedgeGrabState;

	UPROPERTY(VisibleAnywhere, Category = "Input")
	FVector2D MovementInput = FVector2D::ZeroVector;



	UPROPERTY(EditAnywhere, Category = "Cover")
	float CoverTraceDistance = 120.f;

	UPROPERTY(EditAnywhere, Category = "Cover")
	float CoverSnapDistance = 45.f;

	UPROPERTY(EditAnywhere, Category = "Cover")
	float CoverInterpSpeed = 12.f;

	UPROPERTY(BlueprintReadOnly, Category = "Cover")
	bool bCoverRequested = false;

	UPROPERTY(BlueprintReadOnly, Category = "Cover")
	bool bIsInCover = false;

	UPROPERTY(BlueprintReadOnly, Category = "Cover")
	FVector CoverNormal = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Cover")
	FVector CoverPoint = FVector::ZeroVector;

	UFUNCTION(BlueprintImplementableEvent, Category = "Cover")
	void BP_CoverLerp(const FTransform& TargetTransform);

	UFUNCTION(BlueprintImplementableEvent, Category = "Cover")

	void BP_ExitCover();

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool bLerpToCover = false;

	UFUNCTION(BlueprintImplementableEvent, Category = "Ledge")
	void BP_LedgeGrabLerp(const FTransform& TargetTransform);

	UFUNCTION(BlueprintImplementableEvent, Category = "Ledge")

	void BP_LedgeGrabEnd();

	UFUNCTION(BlueprintImplementableEvent, Category = "Game")

	void BP_OnDeath();

	UFUNCTION(BlueprintImplementableEvent, Category = "Audio")

	void BP_PlayAudio();


	bool bClimbUpFromLedge = false;

	bool bLedgeJump = false;


private:



	UPROPERTY(EditAnywhere, Category = "Movement")
	float SneekSpeed = 300.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float WalkSpeed = 600.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float SprintSpeed = 900.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float CrouchWalkingspeed = 100.f;

	bool bIsSprinting = false;

	bool bIsCrouching = false;

	bool bJumpRequested = false;


	UPROPERTY(EditAnywhere, Category = "Movement")
	float LedgeJumpSpeed = 600.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float NormalJumpSpeed = 600.f;


	UPROPERTY(EditAnywhere, Category = "Movement")
	float LedgeWalkSpeed = 200.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float LedgeRightJump = 200.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float maxFallHeight = 1000.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float LedgeBackJump = 300.f;


	//Ledge

	FTransform LedgeGrabTransform;

	bool bCanGrabLedge = true;

	FTimerHandle LedgeCooldownHandle;







public:
	bool isMoving() const {
		return !MovementInput.IsNearlyZero();
	}
	bool isSprinting() const { return bIsSprinting; }

	float getWalkSpeed() const { return WalkSpeed; }
	float getSprintSpeed() const { return SprintSpeed; }

	UFUNCTION(BlueprintCallable, Category = "Movement")
	float GetCurrentVelocity() const;


	void SetMaxSpeed(float NewMaxSpeed);

	//jumpConsume
	bool ConsumeJumpRequest();

	//crouch

	bool IsCrouched() const { return bIsCrouching; }

	float GetCrouchWalkingSpeed() const { return CrouchWalkingspeed; }

	bool WantsCover() const { return bCoverRequested; }

	bool FindCover(FHitResult& OutHit) const;
	void EnterCoverFromHit(const FHitResult& Hit);
	void ExitCover();
	void CoverMoveAlongWall(float AxisValue, float DeltaTime);

	bool bIsLedgeGrabbing = false;
	void StartLedgeGrabCooldown(float Seconds);
	bool CanGrabLedge() const { return bCanGrabLedge; }

	float GetLedgeJumpSpeed() const { return LedgeJumpSpeed; }

	float GetNormalJumpSpeed() const { return NormalJumpSpeed; }

	float GetLedgeWalkSpeed() const { return LedgeWalkSpeed; }

	float GetLedgeRightJump() const { return LedgeRightJump; }

	float GetMaxFallHeight() const { return maxFallHeight; }
	float GetLedgeBackJump() const { return LedgeBackJump; }


	void CoverRequestOff() { bCoverRequested = false; }

	bool HasGroundAhead(float direction) const;

	void MoveWithLedgeGrab(float AxisValue, float DeltaTime);

	void Die();


public:
	
	bool CheckLedge(FTransform& LedgeTransform) const;

	void setLedgeGrabTransform(const FTransform& NewTransform) { LedgeGrabTransform = NewTransform; }

	FTransform getLedgeGrabTransform() const { return LedgeGrabTransform; }


};
