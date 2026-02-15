// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/JumpState.h"
#include "PlayerCharacter/PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UJumpState::Enter(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Jump;
	PlayerCharacter->Jump();

}

void UJumpState::Exit(APlayerCharacter* PlayerCharacter)
{
}

void UJumpState::Update(APlayerCharacter* PlayerCharacter, float DeltaTime)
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
	if (moveComp->IsFalling())
	{
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->FallState);
	}
}

void UJumpState::HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime)
{

}
