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

	FallStartZ = PlayerCharacter->GetActorLocation().Z;
	PlayerCharacter->BP_PlayAudio();
}

void UFallState::Exit(APlayerCharacter* PlayerCharacter)
{

	PlayerCharacter->GetCharacterMovement()->bOrientRotationToMovement = true;
	PlayerCharacter->GetCharacterMovement()->bUseControllerDesiredRotation = true;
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

	// Ledge Detection

	FTransform Ledgelocation;

	if (PlayerCharacter->CheckLedge(Ledgelocation))
	{
		PlayerCharacter->setLedgeGrabTransform(Ledgelocation);
		if (PlayerCharacter->LedgeGrabState)
		{
			PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->LedgeGrabState);
			return;
		}
	}



	if(moveComp->IsFalling())
	{
		return;
	}

	const float FallDistance = FallStartZ - PlayerCharacter->GetActorLocation().Z;

	UE_LOG(LogTemp, Warning, TEXT("Fall Distance: %f"), FallDistance);

	if(FallDistance > PlayerCharacter->GetMaxFallHeight())
	{
		PlayerCharacter->Die();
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
