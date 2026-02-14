// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "StateMachine/PlayerStateBase.h"
#include "IdleState.generated.h"

class ACustomPlayerCharacter;
/**
 * 
 */
UCLASS()
class PROJECT_S_API UIdleState : public UPlayerStateBase
{
	GENERATED_BODY()

public:
	virtual void Enter(ACustomPlayerCharacter* PlayerCharacter) override;
	virtual void Exit(ACustomPlayerCharacter* PlayerCharacter) override;
	virtual void Update(ACustomPlayerCharacter* PlayerCharacter, float DeltaTime) override;
	virtual void HandleInput(ACustomPlayerCharacter* PlayerCharacter, float DeltaTime) override;
	
};
