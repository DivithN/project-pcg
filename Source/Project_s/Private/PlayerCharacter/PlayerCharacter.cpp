// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/PlayerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
APlayerCharacter::APlayerCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	if(UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = WalkSpeed;

		MoveComp->bOrientRotationToMovement = true;
		MoveComp->RotationRate = FRotator(0.f, 540.f, 0.f);
		MoveComp->bUseControllerDesiredRotation = false;
	}

}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}

	//state machine setup

	StateMachine = NewObject<UPlayerStateMachine>(this);

	IdleState = NewObject<UIdleState>(this);
	WalkState = NewObject<UWalkState>(this);
	SprintState = NewObject<USprintState>(this);
	CrouchState = NewObject<UCrouchState>(this);
	JumpState = NewObject<UJumpState>(this);
	FallState = NewObject<UFallState>(this);
	CrouchState = NewObject<UCrouchState>(this);

	StateMachine->Init(this, IdleState);
	
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//state machine update
	if (StateMachine)
	{
		StateMachine->HandleInput(DeltaTime);
		StateMachine->Update(DeltaTime);
	}

}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if(UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Triggered, this, &APlayerCharacter::OnMove);
		EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Completed, this, &APlayerCharacter::OnMoveEnd);

		EnhancedInputComponent->BindAction(IA_Sprint, ETriggerEvent::Started, this, &APlayerCharacter::OnSprintStarted);
		EnhancedInputComponent->BindAction(IA_Sprint, ETriggerEvent::Completed, this, &APlayerCharacter::OnSprintStopped);

		EnhancedInputComponent->BindAction(IA_Look, ETriggerEvent::Triggered, this, &APlayerCharacter::OnLook);

		EnhancedInputComponent->BindAction(IA_Jump, ETriggerEvent::Started, this, &APlayerCharacter::OnJumpStart);
		EnhancedInputComponent->BindAction(IA_Jump, ETriggerEvent::Completed, this, &APlayerCharacter::OnJumpStop);
	}

}

void APlayerCharacter::OnLook(const FInputActionValue& Value)
{
	const FVector2D LookAxisValue = Value.Get<FVector2D>();
	AddControllerYawInput(LookAxisValue.X);
	AddControllerPitchInput(-LookAxisValue.Y);
}

void APlayerCharacter::OnMove(const FInputActionValue& Value)
{
	MovementInput = Value.Get<FVector2D>();
	if (!Controller) return;

	const FRotator CamRot = Controller->GetControlRotation();
	const FRotator YawRot(0.f, CamRot.Yaw, 0.f);

	const FVector ForwardDir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector RightDir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDir, MovementInput.Y);
	AddMovementInput(RightDir, MovementInput.X);
}

void APlayerCharacter::OnMoveEnd(const FInputActionValue& Value)
{
	MovementInput = FVector2D::ZeroVector;
}

void APlayerCharacter::OnSprintStarted(const FInputActionValue& Value)
{
	//GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	bIsSprinting = true;
}

void APlayerCharacter::OnSprintStopped(const FInputActionValue& Value)
{
	//GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	bIsSprinting = false;
}

void APlayerCharacter::OnJumpStart(const FInputActionValue& Value)
{
	bJumpRequested = true;
}

void APlayerCharacter::OnJumpStop(const FInputActionValue& Value)
{
	StopJumping();
}

void APlayerCharacter::SetMaxSpeed(float NewMaxSpeed)
{
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = NewMaxSpeed;
	}
}

bool APlayerCharacter::ConsumeJumpRequest()
{
	if (bJumpRequested)
	{
		bJumpRequested = false;
		return true;
	}
	return false;
}

float APlayerCharacter::GetCurrentVelocity() const
{
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		return MoveComp->Velocity.Size();
	}
	return 0.f;
}

