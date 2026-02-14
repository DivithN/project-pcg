// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/IdleState.h"
#include "PlayerCharacter/CustomPlayerCharacter.h"

void UIdleState::Enter(ACustomPlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Idle;
}

void UIdleState::Exit(ACustomPlayerCharacter* PlayerCharacter)
{
}

void UIdleState::Update(ACustomPlayerCharacter* PlayerCharacter, float DeltaTime)
{
}

void UIdleState::HandleInput(ACustomPlayerCharacter* PlayerCharacter, float DeltaTime)
{
	if (!PlayerCharacter || !PlayerCharacter->StateMachine)
	{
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
