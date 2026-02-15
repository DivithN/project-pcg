// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/FallState.h"
#include "PlayerCharacter/PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UFallState::Enter(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Falling;
}

void UFallState::Exit(APlayerCharacter* PlayerCharacter)
{
}

void UFallState::Update(APlayerCharacter* PlayerCharacter, float DeltaTime)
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

	if(moveComp->IsFalling())
	{
		return;
	}

	const bool bMoving = PlayerCharacter->isMoving();
	const bool bSprinting = PlayerCharacter->isSprinting();

	if (!bMoving)
	{
		if (PlayerCharacter->IdleState)
			PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->IdleState);
		return;
	}

	if (bSprinting)
	{
		if (PlayerCharacter->SprintState)
			PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->SprintState);
		return;
	}

	if (PlayerCharacter->WalkState)
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->WalkState);

}

void UFallState::HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
}
