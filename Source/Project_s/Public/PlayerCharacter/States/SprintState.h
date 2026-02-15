// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StateMachine/PlayerStateBase.h"
#include "SprintState.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_S_API USprintState : public UPlayerStateBase
{
	GENERATED_BODY()

public:
	virtual void Enter(APlayerCharacter* PlayerCharacter) override;
	virtual void Exit(APlayerCharacter* PlayerCharacter) override;
	virtual void Update(APlayerCharacter* PlayerCharacter, float DeltaTime) override;
	virtual void HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime) override;

};

