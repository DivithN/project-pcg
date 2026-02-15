// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PlayerStateMachine.generated.h"


class UPlayerStateBase;

class APlayerCharacter;
/**
 * 
 */
UCLASS()
class PROJECT_S_API UPlayerStateMachine : public UObject
{
	GENERATED_BODY()

public:
	void Init(APlayerCharacter* i_Player, UPlayerStateBase* InitialState);
	void ChangeState(UPlayerStateBase* NewState);

	void HandleInput(float DeltaTime);
	void Update(float DeltaTime);

	UPlayerStateBase* GetCurrentState() const { return CurrentState; }
	APlayerCharacter* GetPlayer() const { return Player; }

private:
	UPROPERTY()
	TObjectPtr<APlayerCharacter> Player;

	UPROPERTY()
	TObjectPtr<UPlayerStateBase> CurrentState;
	
};
