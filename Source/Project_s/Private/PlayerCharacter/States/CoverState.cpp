// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter/States/CoverState.h"
#include "PlayerCharacter/PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UCoverState::Enter(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::InCover;

	PlayerCharacter->GetCharacterMovement()->bOrientRotationToMovement = false;
	PlayerCharacter->GetCharacterMovement()->bUseControllerDesiredRotation = false;
    PlayerCharacter->BP_PlayAudio();
}

void UCoverState::Exit(APlayerCharacter* PlayerCharacter)
{
    PlayerCharacter->GetCharacterMovement()->bOrientRotationToMovement = true;
	PlayerCharacter->GetCharacterMovement()->bUseControllerDesiredRotation = true;
}

void UCoverState::Update(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
    if (!PlayerCharacter) return;

    const float Side = PlayerCharacter->MovementInput.X;
    PlayerCharacter->CoverMoveAlongWall(Side, DeltaTime);
}

void UCoverState::HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
    if (!PlayerCharacter || !PlayerCharacter->StateMachine) return;

    if (!PlayerCharacter->bIsInCover)
    {
        FHitResult Hit;
        if (PlayerCharacter->WantsCover() && PlayerCharacter->FindCover(Hit))
        {
            PlayerCharacter->EnterCoverFromHit(Hit);
            return;
        }
        else
        {
            PlayerCharacter->CoverRequestOff();
        }

        if (PlayerCharacter->isMoving())
        {
            if (PlayerCharacter->isSprinting() && PlayerCharacter->SprintState)
            {
                PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->SprintState);
            }
            else if (PlayerCharacter->WalkState)
            {
                PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->WalkState);
            }
        }
        else if (PlayerCharacter->IdleState)
        {
            PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->IdleState);
        }
        return;
    }


    if (!PlayerCharacter->WantsCover())
    {
        PlayerCharacter->ExitCover();
        if (PlayerCharacter->isMoving() && PlayerCharacter->WalkState) PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->WalkState);
        else if (PlayerCharacter->IdleState) PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->IdleState);
        return;
    }
}
