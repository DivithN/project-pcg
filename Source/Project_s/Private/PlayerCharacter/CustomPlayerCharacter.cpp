// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/CustomPlayerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "PlayerCharacter/States/IdleState.h"
#include "StateMachine/PlayerStateMachine.h"


// Sets default values
ACustomPlayerCharacter::ACustomPlayerCharacter()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
	RootComponent = CapsuleComponent;

	CapsuleComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CapsuleComponent->SetCollisionObjectType(ECC_Pawn);

	CapsuleComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	CapsuleComponent->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CapsuleComponent->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	CapsuleComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	CapsuleComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	CapsuleComponent->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	

	MeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->TargetArmLength = 300.f;
	SpringArmComponent->bUsePawnControlRotation = true;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);
	CameraComponent->bUsePawnControlRotation = false;


	MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComponent"));
	MovementComponent->UpdatedComponent = RootComponent;
	MovementComponent->MaxSpeed = WalkSpeed;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

}

// Called when the game starts or when spawned
void ACustomPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{

		if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}

	}

	// Initialize state machine

	StateMachine = NewObject<UPlayerStateMachine>(this);

	IdleState = NewObject<UIdleState>(this);
	WalkState = NewObject<UWalkState>(this);
	SprintState = NewObject<USprintState>(this);
	CrouchState = NewObject<UCrouchState>(this);
	JumpState = NewObject<UJumpState>(this);

	//StateMachine->Init(this, IdleState);
}

// Called every frame
void ACustomPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//gravity
	{
		FVector Loc = GetActorLocation();
		Loc.Z += Gravity * DeltaTime;
		SetActorLocation(Loc, true);
	}

	if(bOrientRotationToMovement && !GetVelocity().IsNearlyZero())
	{
		FRotator TargetRotation = GetVelocity().ToOrientationRotator();
		TargetRotation.Pitch = 0.f;
		TargetRotation.Roll = 0.f;
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, RotationInterpSpeed));
	}

	//state machine update
	if (StateMachine)
	{
		StateMachine->HandleInput(DeltaTime);
		StateMachine->Update(DeltaTime);
	}

}

// Called to bind functionality to input
void ACustomPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(IA_Look, ETriggerEvent::Triggered, this, &ACustomPlayerCharacter::OnLook);

		//EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Started, this, &ACustomPlayerCharacter::OnMove);
		EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ACustomPlayerCharacter::OnMove);
		EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Completed, this, &ACustomPlayerCharacter::OnMoveEnd);
		EnhancedInputComponent->BindAction(IA_Sprint, ETriggerEvent::Started, this, &ACustomPlayerCharacter::OnSprintStarted);
		EnhancedInputComponent->BindAction(IA_Sprint, ETriggerEvent::Completed, this, &ACustomPlayerCharacter::OnSprintStopped);
	}

}

void ACustomPlayerCharacter::OnLook(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	if(APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->AddPitchInput(-LookAxisVector.Y);
		PC->AddYawInput(LookAxisVector.X);
	}
}

void ACustomPlayerCharacter::OnMove(const FInputActionValue& Value)
{
	MovementInput = Value.Get<FVector2D>();
	if (Controller)
	{
		FRotator ControlRotation = Controller->GetControlRotation();
		ControlRotation.Pitch = 0.f;
		ControlRotation.Roll = 0.f;
		FVector ForwardVector = FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::X);
		FVector RightVector = FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(ForwardVector, MovementInput.Y);
		AddMovementInput(RightVector, MovementInput.X);
	}
}

void ACustomPlayerCharacter::OnMoveEnd(const FInputActionValue& Value)
{
	MovementInput = FVector2D::ZeroVector;
}

void ACustomPlayerCharacter::OnSprintStarted(const FInputActionValue& Value)
{
	bIsSprinting = true;
}

void ACustomPlayerCharacter::OnSprintStopped(const FInputActionValue& Value)
{
	bIsSprinting = false;
}

float ACustomPlayerCharacter::GetCurrentVelocity() const
{
	float CurrentSpeed = 0.f;
	if(MovementComponent)
	{
		CurrentSpeed = MovementComponent->Velocity.Size();
	}
	return CurrentSpeed;
	
}

void ACustomPlayerCharacter::SetMaxSpeed(float NewMaxSpeed)
{
	if (MovementComponent)
	{
		MovementComponent->MaxSpeed = NewMaxSpeed;
	}
}

