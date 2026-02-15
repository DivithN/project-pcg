#include "PlayerCharacter/States/LedgeGrabState.h"
#include "PlayerCharacter/PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/StaticMeshComponent.h"

void ULedgeGrabState::Enter(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->CurrentPlayerState = EPlayerState::LedgeGrabbing;
	//PlayerCharacter->GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Flying);
	PlayerCharacter->bIsLedgeGrabbing = true;
	//PlayerCharacter->SetActorLocation(PlayerCharacter->getLedgeGrabTransform().GetLocation(), true);
	//PlayerCharacter->SetActorRotation(PlayerCharacter->getLedgeGrabTransform().GetRotation());

	FTransform LedgeTransform = PlayerCharacter->getLedgeGrabTransform();

	PlayerCharacter->BP_LedgeGrabLerp(LedgeTransform);

	PlayerCharacter->GetCharacterMovement()->StopMovementImmediately();
	PlayerCharacter->GetCharacterMovement()->DisableMovement();
}

void ULedgeGrabState::Exit(APlayerCharacter* PlayerCharacter)
{
	if(!PlayerCharacter)
	{
		return;
	}
	PlayerCharacter->bIsLedgeGrabbing = true;

	PlayerCharacter->GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Falling);
}

void ULedgeGrabState::Update(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
	if(!PlayerCharacter || !PlayerCharacter->StateMachine)
	{
		return;
	}
	if (PlayerCharacter->ConsumeJumpRequest())
	{
		FVector JumpDirection = PlayerCharacter->GetActorForwardVector() + FVector(0.f, 0.f, 1.f);
		JumpDirection.Normalize();
		//PlayerCharacter->LaunchCharacter(JumpDirection * PlayerCharacter->getJumpLaunchVelocity(), true, true);

		PlayerCharacter->bLedgeJump = true;
		PlayerCharacter->BP_LedgeGrabEnd();
		PlayerCharacter->StateMachine->ChangeState(PlayerCharacter->JumpState);
		return;

	}
}

void ULedgeGrabState::HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime)
{
}