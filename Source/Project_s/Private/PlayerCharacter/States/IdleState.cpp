// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/IdleState.h"
#include "PlayerCharacter/PlayerCharacter.h"

void UIdleState::Enter(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Idle;
}

void UIdleState::Exit(APlayerCharacter* PlayerCharacter)
{
}

void UIdleState::Update(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
}

void UIdleState::HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
	if (!PlayerCharacter || !PlayerCharacter->StateMachine)
	{
		return;
	}

	if (PlayerCharacter->ConsumeJumpRequest() && PlayerCharacter->JumpState)
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->JumpState);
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


}
