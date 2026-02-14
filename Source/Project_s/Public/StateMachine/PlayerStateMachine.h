// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PlayerStateMachine.generated.h"


class UPlayerStateBase;

class ACustomPlayerCharacter;
/**
 * 
 */
UCLASS()
class PROJECT_S_API UPlayerStateMachine : public UObject
{
	GENERATED_BODY()

public:
	void Init(ACustomPlayerCharacter* i_Player, UPlayerStateBase* InitialState);
	void ChangeState(UPlayerStateBase* NewState);

	void HandleInput(float DeltaTime);
	void Update(float DeltaTime);

	UPlayerStateBase* GetCurrentState() const { return CurrentState; }
	ACustomPlayerCharacter* GetPlayer() const { return Player; }

private:
	UPROPERTY()
	TObjectPtr<ACustomPlayerCharacter> Player;

	UPROPERTY()
	TObjectPtr<UPlayerStateBase> CurrentState;
	
};
