// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PlayerStateBase.generated.h"

/**
 * 
 */
class ACustomPlayerCharacter;

UCLASS()
class PROJECT_S_API UPlayerStateBase : public UObject
{
	GENERATED_BODY()

public:
	virtual void Enter(ACustomPlayerCharacter* PlayerCharacter);
	virtual void Exit(ACustomPlayerCharacter* PlayerCharacter);
	virtual void Update(ACustomPlayerCharacter* PlayerCharacter, float DeltaTime);
	virtual void HandleInput(ACustomPlayerCharacter* PlayerCharacter, float DeltaTime);
	
};
