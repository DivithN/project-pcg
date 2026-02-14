// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/SprintState.h"
#include "PlayerCharacter/CustomPlayerCharacter.h"

void USprintState::Enter(ACustomPlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Sprinting;
	PlayerCharacter->SetMaxSpeed(PlayerCharacter->getSprintSpeed());
}

void USprintState::Exit(ACustomPlayerCharacter* PlayerCharacter)
{
}

void USprintState::Update(ACustomPlayerCharacter* PlayerCharacter, float DeltaTime)
{
}

void USprintState::HandleInput(ACustomPlayerCharacter* PlayerCharacter, float DeltaTime)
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
}
