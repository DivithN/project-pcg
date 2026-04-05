// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/JumpState.h"
#include "PlayerCharacter/PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UJumpState::Enter(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Jump;

	UCharacterMovementComponent* Move = PlayerCharacter->GetCharacterMovement();
	if (!Move) return;



	if(PlayerCharacter->bLedgeJump)
	{
		PlayerCharacter->StartLedgeGrabCooldown(0.5f);
		FVector rightVector = PlayerCharacter->GetActorRightVector();
		FVector forwardVector = PlayerCharacter->GetActorForwardVector();

		if(PlayerCharacter->MovementInput.X > 0.f)
		{
			rightVector *= PlayerCharacter->GetLedgeRightJump();
			Move->bOrientRotationToMovement = false;
			Move->bUseControllerDesiredRotation = false;
			PlayerCharacter->LaunchCharacter(FVector(rightVector.X, rightVector.Y, PlayerCharacter->GetLedgeJumpSpeed() / 2), false, true);
		}
		else if(PlayerCharacter->MovementInput.X < 0.f)
		{
			rightVector *= -PlayerCharacter->GetLedgeRightJump();
			Move->bOrientRotationToMovement = false;
			Move->bUseControllerDesiredRotation = false;
			PlayerCharacter->LaunchCharacter(FVector(rightVector.X, rightVector.Y, PlayerCharacter->GetLedgeJumpSpeed() / 2), false, true);
		}
		else if (PlayerCharacter->MovementInput.Y < 0.f)
		{
			forwardVector *= -PlayerCharacter->GetLedgeBackJump();
			Move->bOrientRotationToMovement = false;
			Move->bUseControllerDesiredRotation = false;
			PlayerCharacter->LaunchCharacter(FVector(forwardVector.X, forwardVector.Y, PlayerCharacter->GetLedgeJumpSpeed() / 2), false, true);
			
			FRotator currentRotation = PlayerCharacter->GetActorRotation();

			PlayerCharacter->SetActorRotation(FRotator(currentRotation.Pitch, currentRotation.Yaw + 180.f, currentRotation.Roll));
		}
		else
		{
			PlayerCharacter->LaunchCharacter(FVector(0.f, 0.f, PlayerCharacter->GetLedgeJumpSpeed()), false, true);
		}
		PlayerCharacter->bLedgeJump = false;
	}
	else
	{
		PlayerCharacter->StartLedgeGrabCooldown(0.3f);
		PlayerCharacter->GetCharacterMovement()->JumpZVelocity = PlayerCharacter->GetNormalJumpSpeed();
		PlayerCharacter->Jump();

	}

	PlayerCharacter->BP_PlayAudio();

}

void UJumpState::Exit(APlayerCharacter* PlayerCharacter)
{
}

void UJumpState::Update(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
	if(!PlayerCharacter || !PlayerCharacter->StateMachine)
	{
		return;
	}
	UCharacterMovementComponent* moveComp = PlayerCharacter->GetCharacterMovement();
	if(!moveComp)
	{
		return;
	}
	if (moveComp->IsFalling())
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->FallState);
	}
}

void UJumpState::HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime)
{

}
