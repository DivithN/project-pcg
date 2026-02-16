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
	SpringArmComponent->SetupAttachment(GetMesh());

	SpringArmComponent->SetRelativeLocation(FVector(0.f, 0.f, 90.f));
	SpringArmComponent->TargetArmLength = 300.f;
	SpringArmComponent->SocketOffset = FVector(0.f, 50.f, 50.f);
	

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
		MoveComp->GetNavAgentPropertiesRef().bCanCrouch = true;
		MoveComp->bCanWalkOffLedges = true;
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
	CoverState = NewObject<UCoverState>(this);
	LedgeGrabState = NewObject<ULedgeGrabState>(this);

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

		EnhancedInputComponent->BindAction(IA_Crouch, ETriggerEvent::Started, this, &APlayerCharacter::OnCrouchStart);
		EnhancedInputComponent->BindAction(IA_Crouch, ETriggerEvent::Completed, this, &APlayerCharacter::OnCrouchStop);

		EnhancedInputComponent->BindAction(IA_Cover, ETriggerEvent::Started, this, &APlayerCharacter::OnCoverPressed);
		EnhancedInputComponent->BindAction(IA_Cover, ETriggerEvent::Completed, this, &APlayerCharacter::OnCoverReleased);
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
	/*if (bIsCrouching)
	{
		MovementInput = FVector2D::ZeroVector;
		return;
	}*/

	if(bLerpToCover)
	{
		MovementInput = FVector2D::ZeroVector;
		return;
	}




	MovementInput = Value.Get<FVector2D>();

	if (bIsLedgeGrabbing)
	{
		return;
	}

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

void APlayerCharacter::OnCrouchStart(const FInputActionValue& Value)
{
	bIsCrouching = true;
}

void APlayerCharacter::OnCrouchStop(const FInputActionValue& Value)
{
	bIsCrouching = false;
}

void APlayerCharacter::OnCoverPressed(const FInputActionValue& Value)
{
	bCoverRequested = !bCoverRequested;
}

void APlayerCharacter::OnCoverReleased(const FInputActionValue& Value)
{
	//bCoverRequested = false;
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

bool APlayerCharacter::FindCover(FHitResult& OutHit) const
{
	if (!Controller) return false;

	FVector Start = GetActorLocation();
	FVector Forward = GetActorForwardVector();
	FVector End = Start + Forward * CoverTraceDistance;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 1.f);

	return GetWorld()->LineTraceSingleByChannel(
		OutHit, Start, End, ECC_Visibility, Params
	) && OutHit.bBlockingHit;
	//draw debug line

}

void APlayerCharacter::EnterCoverFromHit(const FHitResult& Hit)
{
	CoverNormal = Hit.ImpactNormal;
	CoverPoint = Hit.ImpactPoint;

	const FVector TargetLoc = CoverPoint + CoverNormal * CoverSnapDistance;

	FVector NewLoc(TargetLoc.X, TargetLoc.Y, GetActorLocation().Z);


	FVector WallTangent = FVector::CrossProduct(CoverNormal, FVector::UpVector);
	WallTangent.Normalize();

	FTransform CoverTargetTransform;

	CoverTargetTransform.SetLocation(NewLoc);
	CoverTargetTransform.SetRotation(FRotator(0.f, WallTangent.Rotation().Yaw, 0.f).Quaternion());

	BP_CoverLerp(CoverTargetTransform);


	bIsInCover = true;

	SetMaxSpeed(CrouchWalkingspeed);
}

void APlayerCharacter::ExitCover()
{
	bIsInCover = false;
	CoverNormal = FVector::ZeroVector;
	CoverPoint = FVector::ZeroVector;
	BP_ExitCover();

	// restore speed
	SetMaxSpeed(bIsSprinting ? SprintSpeed : WalkSpeed);
}

void APlayerCharacter::CoverMoveAlongWall(float AxisValue, float DeltaTime)
{
	if (!bIsInCover) return;



	FVector Tangent = FVector::CrossProduct(CoverNormal, FVector::UpVector);
	Tangent.Normalize();



	AddMovementInput(Tangent, AxisValue);


	FHitResult Hit;
	FVector Start = GetActorLocation();
	FVector End = Start - CoverNormal * CoverTraceDistance;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	// Draw debug line
	DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 0.1f);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) && Hit.bBlockingHit)
	{
		FVector Target = Hit.ImpactPoint + Hit.ImpactNormal * CoverSnapDistance;
		FVector Current = GetActorLocation();
		FVector Desired(Target.X, Target.Y, Current.Z);

		FVector Smoothed = FMath::VInterpTo(Current, Desired, DeltaTime, CoverInterpSpeed);
		SetActorLocation(Smoothed);
		CoverNormal = Hit.ImpactNormal;
	}
	else
	{

		ExitCover();
		if (StateMachine && WalkState) StateMachine->ChangeState(WalkState);
	}
}

void APlayerCharacter::StartLedgeGrabCooldown(float Seconds)
{
	bCanGrabLedge = false;
	GetWorldTimerManager().ClearTimer(LedgeCooldownHandle);
	GetWorldTimerManager().SetTimer(
		LedgeCooldownHandle,
		[this]() { bCanGrabLedge = true; },
		Seconds,
		false
	);
}

bool APlayerCharacter::HasGroundAhead(float direction) const
{
	FHitResult Hit;
	/*FVector Start = GetActorLocation() + MoveDir * CheckDistance + FVector(0.f, 0.f, 50.f);
	FVector End = Start - FVector(0.f, 0.f, DownTrace);
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	DrawDebugLine(GetWorld(), Start, End, FColor::Magenta, false, 10.f);
	return GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) && Hit.bBlockingHit;*/

	/*FVector Start = GetActorForwardVector() * 50.f + GetActorLocation();
	FVector End = Start + MoveDir * CheckDistance;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	DrawDebugLine(GetWorld(), Start, End, FColor::Magenta, false, 1.f);
	return GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) && Hit.bBlockingHit;*/

	FVector ActorLoc = GetActorLocation();
	FVector ActorForwardOffset = GetActorForwardVector() * 50.f;
	FVector ActorRightOffset = GetActorRightVector() * direction * 50.f;

	FVector Start = ActorLoc + ActorForwardOffset + ActorRightOffset + FVector(0.f, 0.f, 50.f);
	FVector End = ActorLoc + ActorForwardOffset + ActorRightOffset;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	DrawDebugLine(GetWorld(), Start, End, FColor::Magenta, false, 1.f);
	return GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) && Hit.bBlockingHit;
}

void APlayerCharacter::MoveWithLedgeGrab(float AxisValue, float DeltaTime)
{
	if (FMath::IsNearlyZero(AxisValue)) return;

	FVector right = GetActorRightVector();

	if(!HasGroundAhead(FMath::Sign(AxisValue)))
	{
		GetCharacterMovement()->Velocity = FVector::ZeroVector;
		return;
	}

	//UE_LOG(LogTemp, Log, TEXT("Moving with ledge grab, axis value: %f"), AxisValue);

	AddMovementInput(right, AxisValue);
}

void APlayerCharacter::Die()
{
	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));

	GetCharacterMovement()->DisableMovement();

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BP_OnDeath();
}

bool APlayerCharacter::CheckLedge(FTransform& LedgeTransform) const
{
	if (!bCanGrabLedge) return false;

    FHitResult WallHit;

    FVector ActorLoc = GetActorLocation();
	FVector Start = ActorLoc + FVector(0.f, 0.f, 50.f); 
    FVector End   = Start + GetActorForwardVector() * 100.f;

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    bool bHitWall = GetWorld()->LineTraceSingleByChannel(WallHit, Start, End, ECC_Visibility, Params);
	DrawDebugLine(GetWorld(), Start, bHitWall ? WallHit.ImpactPoint : End, FColor::Blue, false, 10.f);
    if (!bHitWall || !WallHit.bBlockingHit) return false;

    FHitResult LedgeHit;

    const FVector WallNormal = WallHit.ImpactNormal.GetSafeNormal();
    const FVector WallPoint  = WallHit.ImpactPoint;

    Start = WallPoint + FVector(0.f, 0.f, 100.f) - WallNormal * 10.f;
    End   = Start - FVector(0.f, 0.f, 120.f);

    bool bHitLedge = GetWorld()->LineTraceSingleByChannel(LedgeHit, Start, End, ECC_Visibility, Params);
	DrawDebugLine(GetWorld(), Start, bHitLedge ? LedgeHit.ImpactPoint : End, FColor::Yellow, false, 10.f);

	UE_LOG(LogTemp, Log, TEXT("Ledge hit impact normal: %s"), *LedgeHit.ImpactNormal.ToString());

	FHitResult LedgeSurfaceHit;

	Start = LedgeHit.ImpactPoint;
	Start.Z += 10.f;
	End = Start - WallNormal * -30.f;

	bool bHitLedgeSurface = GetWorld()->LineTraceSingleByChannel(LedgeSurfaceHit, Start, End, ECC_Visibility, Params);

	DrawDebugLine(GetWorld(), Start, bHitLedgeSurface ? LedgeSurfaceHit.ImpactPoint : End, FColor::Cyan, false, 10.f);

	if(bHitLedgeSurface)
		return false;

    if (!bHitLedge || !LedgeHit.bBlockingHit) return false;

	const bool bSameComponent = WallHit.GetComponent() == LedgeHit.GetComponent();
	const bool bSameActor = WallHit.GetActor() == LedgeHit.GetActor();

	if (!bSameComponent || !bSameActor)
	{
		return false;
	}


    FRotator HangRot = (-WallNormal).Rotation();
    HangRot.Pitch = 0.f;
    HangRot.Roll  = 0.f;

    const float OffWall = 35.f;

    const float DistToPlane = FVector::DotProduct(ActorLoc - WallPoint, WallNormal);
    const float MoveDelta   = OffWall - DistToPlane;

    FVector HangLocation = ActorLoc + WallNormal * MoveDelta;

    HangLocation.Z = LedgeHit.ImpactPoint.Z;

    LedgeTransform = FTransform(HangRot, HangLocation);

    UE_LOG(LogTemp, Log, TEXT("Ledge found at location: %s"), *HangLocation.ToString());
    return true;
}


float APlayerCharacter::GetCurrentVelocity() const
{
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		return MoveComp->Velocity.Size();
	}
	return 0.f;
}

