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


private:


	UPROPERTY(VisibleAnywhere, Category = "Input")
	FVector2D MovementInput = FVector2D::ZeroVector;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float SneekSpeed = 300.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float WalkSpeed = 600.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float SprintSpeed = 900.f;

	bool bIsSprinting = false;

	bool bIsCrouching = false;

	bool bJumpRequested = false;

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


};
