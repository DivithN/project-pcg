// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/IdleState.h"
#include "PlayerCharacter/CustomPlayerCharacter.h"

void UIdleState::Enter(ACustomPlayerCharacter* PlayerCharacter)
{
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
}
