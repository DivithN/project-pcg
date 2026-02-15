// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StateMachine/PlayerStateBase.h"
#include "FallState.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_S_API UFallState : public UPlayerStateBase
{
	GENERATED_BODY()

private:
	float FallStartZ = 0.f;

public:
	virtual void Enter(APlayerCharacter* PlayerCharacter) override;
	virtual void Exit(APlayerCharacter* PlayerCharacter) override;
	virtual void Update(APlayerCharacter* PlayerCharacter, float DeltaTime) override;
	virtual void HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime) override;

};