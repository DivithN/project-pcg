// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "PlayerMoveState.h"

#include "StateMachine/PlayerStateMachine.h"
#include "States/IdleState.h"
#include "States/WalkState.h"
#include "States/SprintState.h"
#include "States/CrouchState.h"
#include "States/JumpState.h"

#include "CustomPlayerCharacter.generated.h"

class UCapsuleComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UFloatingPawnMovement;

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



UCLASS()
class PROJECT_S_API ACustomPlayerCharacter : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACustomPlayerCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCapsuleComponent* CapsuleComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USkeletalMeshComponent* MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USpringArmComponent* SpringArmComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UCameraComponent* CameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UFloatingPawnMovement* MovementComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputMappingContext> InputMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputAction> IA_Move;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputAction> IA_Sprint;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr< UInputAction> IA_Look;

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

private:

	UPROPERTY(EditAnywhere, Category = "Movement")
	float Gravity = -980.f;

	//movement
	UPROPERTY(EditAnywhere, Category = "Movement")
	float WalkSpeed = 600.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float SprintSpeed = 900.f;


	UPROPERTY(EditAnywhere, Category = "Movement|Rotation")
	bool bOrientRotationToMovement = true;

	UPROPERTY(EditAnywhere, Category = "Movement|Rotation")
	float RotationInterpSpeed = 10.f;

	UPROPERTY(VisibleAnywhere, Category = "Input")
	FVector2D MovementInput = FVector2D::ZeroVector;

	UPROPERTY(VisibleAnywhere, Category = "Input")
	bool bIsSprinting = false;

	// jumping

	UPROPERTY(EditAnywhere, Category = "Jumping")
	float JumpHeight = 600.f;



public:
	FVector2D GetMovementInput() const { return MovementInput; }
	bool isMoving() const { 
		return !MovementInput.IsNearlyZero(); }
	bool isSprinting() const { return bIsSprinting; }

	float getWalkSpeed() const { return WalkSpeed; }
	float getSprintSpeed() const { return SprintSpeed; }

	UFUNCTION(BlueprintCallable, Category = "Movement")
	float GetCurrentVelocity() const;


	void SetMaxSpeed(float NewMaxSpeed);
};
