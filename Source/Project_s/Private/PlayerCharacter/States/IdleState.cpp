// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/IdleState.h"
#include "PlayerCharacter/PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UIdleState::Enter(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Idle;
	PlayerCharacter->BP_PlayAudio();
}

void UIdleState::Exit(APlayerCharacter* PlayerCharacter)
{
}

void UIdleState::Update(APlayerCharacter* PlayerCharacter, float DeltaTime)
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

void UIdleState::HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
	if (!PlayerCharacter || !PlayerCharacter->StateMachine)
	{
		return;
	}
	if (PlayerCharacter->WantsCover() && PlayerCharacter->CoverState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->CoverState);
		UE_LOG(LogTemp, Warning, TEXT("Idle to cover state"));
		return;
	}

	if (PlayerCharacter->ConsumeJumpRequest() && PlayerCharacter->JumpState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->JumpState);
		UE_LOG(LogTemp, Warning, TEXT("Idle to jump state"));
		return;
	}

	if (PlayerCharacter->isMoving())
	{
		if (PlayerCharacter->isSprinting() && PlayerCharacter->SprintState)
		{
			PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->SprintState);
			UE_LOG(LogTemp, Warning, TEXT("Idle to sprint state"));
			return;
		}
		if(PlayerCharacter->WalkState)
		{
			PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->WalkState);
			UE_LOG(LogTemp, Warning, TEXT("Idle to walk state"));
			return;
		}
	}

	if (PlayerCharacter->IsCrouched() && PlayerCharacter->CrouchState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->CrouchState);
		UE_LOG(LogTemp, Warning, TEXT("Idle to crouch state"));
		return;
	}


}
