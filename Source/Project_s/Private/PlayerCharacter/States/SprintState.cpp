// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/SprintState.h"
#include "PlayerCharacter/PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void USprintState::Enter(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Sprinting;
	PlayerCharacter->SetMaxSpeed(PlayerCharacter->getSprintSpeed());
	PlayerCharacter->BP_PlayAudio();
}

void USprintState::Exit(APlayerCharacter* PlayerCharacter)
{
}

void USprintState::Update(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
	UCharacterMovementComponent* Move = PlayerCharacter->GetCharacterMovement();
	if (!Move) return;

	if (Move->IsFalling())
	{
		if (PlayerCharacter->FallState)
		{
			PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->FallState);
			return;
		}
	}
}

void USprintState::HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
	if(!PlayerCharacter || !PlayerCharacter->StateMachine)
	{
		return;
	}
	if (PlayerCharacter->WantsCover() && PlayerCharacter->CoverState)
	{
		UE_LOG(LogTemp, Warning, TEXT("Sprint to cover state"));
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->CoverState);
		return;
	}
	if (!PlayerCharacter->isMoving())
	{
		if (PlayerCharacter->IdleState)
		{
			PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->IdleState);
			UE_LOG(LogTemp, Warning, TEXT("Sprint to idle state"));
			return;
		}
	}
	else if (!PlayerCharacter->isSprinting() && PlayerCharacter->WalkState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->WalkState);
		UE_LOG(LogTemp, Warning, TEXT("Sprint to walk state"));
		return;
	}
	if (PlayerCharacter->ConsumeJumpRequest() && PlayerCharacter->JumpState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->JumpState);
		UE_LOG(LogTemp, Warning, TEXT("Sprint to jump state"));
		return;
	}
	if (PlayerCharacter->IsCrouched() && PlayerCharacter->CrouchState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->CrouchState);
		UE_LOG(LogTemp, Warning, TEXT("Sprint to crouch state"));
		return;
	}
}
