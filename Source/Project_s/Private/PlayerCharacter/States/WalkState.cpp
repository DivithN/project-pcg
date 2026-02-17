// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/WalkState.h"
#include "PlayerCharacter/PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UWalkState::Enter(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Walking;
	PlayerCharacter->SetMaxSpeed(PlayerCharacter->getWalkSpeed());
	PlayerCharacter->BP_PlayAudio();
}

void UWalkState::Exit(APlayerCharacter* PlayerCharacter)
{
}

void UWalkState::Update(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
	UCharacterMovementComponent* Move = PlayerCharacter->GetCharacterMovement();	
	if (!Move) return;

	if(Move->IsFalling())
	{
		if (PlayerCharacter->FallState)
		{
			PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->FallState);
			return;
		}
	}
}

void UWalkState::HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
	if(!PlayerCharacter || !PlayerCharacter->StateMachine)
	{
		return;
	}
	if (PlayerCharacter->WantsCover() && PlayerCharacter->CoverState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->CoverState);
		UE_LOG(LogTemp, Warning, TEXT("Walk to cover state"));
		return;
	}
	if (!PlayerCharacter->isMoving())
	{
		if (PlayerCharacter->IdleState)
		{
			PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->IdleState);
			UE_LOG(LogTemp, Warning, TEXT("Walk to idle state"));
			return;
		}
	}
	else if (PlayerCharacter->isSprinting() && PlayerCharacter->SprintState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->SprintState);
		UE_LOG(LogTemp, Warning, TEXT("Walk to sprint state"));
		return;
	}
	if (PlayerCharacter->ConsumeJumpRequest() && PlayerCharacter->JumpState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->JumpState);
		UE_LOG(LogTemp, Warning, TEXT("Walk to jump state"));
		return;
	}
	if (PlayerCharacter->IsCrouched() && PlayerCharacter->CrouchState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->CrouchState);
		UE_LOG(LogTemp, Warning, TEXT("Walk to crouch state"));
		return;
	}

}
