#pragma once

#include "CoreMinimal.h"
#include "StateMachine/PlayerStateBase.h"
#include "LedgeGrabState.generated.h"

/**
 *
 */
UCLASS()
class PROJECT_S_API ULedgeGrabState : public UPlayerStateBase
{
	GENERATED_BODY()

public:
	virtual void Enter(APlayerCharacter* PlayerCharacter) override;
	virtual void Exit(APlayerCharacter* PlayerCharacter) override;
	virtual void Update(APlayerCharacter* PlayerCharacter, float DeltaTime) override;
	virtual void HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime) override;

};
