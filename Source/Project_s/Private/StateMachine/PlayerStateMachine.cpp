// Fill out your copyright notice in the Description page of Project Settings.


#include "StateMachine/PlayerStateMachine.h"
#include "StateMachine/PlayerStateBase.h"
#include "PlayerCharacter/CustomPlayerCharacter.h"

void UPlayerStateMachine::Init(ACustomPlayerCharacter* i_Player, UPlayerStateBase* InitialState)
{
	Player = i_Player;
	CurrentState = InitialState;
	if(CurrentState && Player)
	{
		CurrentState->Enter(Player);
	}
}

void UPlayerStateMachine::ChangeState(UPlayerStateBase* NewState)
{
	if(!Player || !NewState || NewState == CurrentState)
	{
		return;
	}

	if(CurrentState)
	{
		CurrentState->Exit(Player);
	}

	CurrentState = NewState;
	CurrentState->Enter(Player);

}

void UPlayerStateMachine::HandleInput(float DeltaTime)
{
	if(CurrentState && Player)
	{
		CurrentState->HandleInput(Player, DeltaTime);
	}
}

void UPlayerStateMachine::Update(float DeltaTime)
{
	if(CurrentState && Player)
	{
		CurrentState->Update(Player, DeltaTime);
	}
}