// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/WalkState.h"
#include "PlayerCharacter/CustomPlayerCharacter.h"

void UWalkState::Enter(ACustomPlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Walking;
	PlayerCharacter->SetMaxSpeed(PlayerCharacter->getWalkSpeed());
}

void UWalkState::Exit(ACustomPlayerCharacter* PlayerCharacter)
{
}

void UWalkState::Update(ACustomPlayerCharacter* PlayerCharacter, float DeltaTime)
{
}

void UWalkState::HandleInput(ACustomPlayerCharacter* PlayerCharacter, float DeltaTime)
{
	if(!PlayerCharacter || !PlayerCharacter->StateMachine)
	{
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
}
