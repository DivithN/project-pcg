// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PlayerStateBase.generated.h"

/**
 * 
 */
class APlayerCharacter;

UCLASS()
class PROJECT_S_API UPlayerStateBase : public UObject
{
	GENERATED_BODY()

public:
	virtual void Enter(APlayerCharacter* PlayerCharacter);
	virtual void Exit(APlayerCharacter* PlayerCharacter);
	virtual void Update(APlayerCharacter* PlayerCharacter, float DeltaTime);
	virtual void HandleInput(APlayerCharacter* PlayerCharacter, float DeltaTime);
	
};
