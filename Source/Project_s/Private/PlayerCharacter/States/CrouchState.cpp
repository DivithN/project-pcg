// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/CrouchState.h"
#include "PlayerCharacter/PlayerCharacter.h"

void UCrouchState::Enter(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::Crouching;
	PlayerCharacter->Crouch();
	PlayerCharacter->SetMaxSpeed(PlayerCharacter->GetCrouchWalkingSpeed());
	PlayerCharacter->BP_PlayAudio();
}

void UCrouchState::Exit(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->UnCrouch();
	PlayerCharacter->SetMaxSpeed(PlayerCharacter->getWalkSpeed());
}

void UCrouchState::Update(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
}

void UCrouchState::HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
	if (!PlayerCharacter || !PlayerCharacter->StateMachine) return;

	if (!PlayerCharacter->IsCrouched())
	{
		const bool bMoving = PlayerCharacter->isMoving();



		if (PlayerCharacter->WalkState)
			PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->WalkState);

		return;
	}

}
