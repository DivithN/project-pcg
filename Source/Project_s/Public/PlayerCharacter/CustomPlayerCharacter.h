// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "PlayerMoveState.h"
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

	void OnMove(const FInputActionValue& Value);

	void OnSprintStarted(const FInputActionValue& Value);

	void OnSprintStopped(const FInputActionValue& Value);


public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Player State")
	EPlayerState CurrentPlayerState = EPlayerState::Idle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State Machine")
	TObjectPtr<UPlayerStateMachine> StateMachine;

	/*UPROPERTY(EditDefaultsOnly, Category = "State Machine")
	TObjectPtr<UIdleState> IdleState;

	UPROPERTY(EditDefaultsOnly, Category = "State Machine")
	TObjectPtr<UWalkState> WalkState;

	UPROPERTY(EditDefaultsOnly, Category = "State Machine")
	TObjectPtr<USprintState> SprintState;*/

private:
	UPROPERTY(EditAnywhere, Category = "Movement")
	float WalkSpeed = 600.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float SprintSpeed = 900.f;
};
