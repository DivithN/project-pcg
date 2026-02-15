#pragma once

#include "PlayerMoveState.generated.h"


UENUM(BlueprintType)
enum class EPlayerState : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Walking UMETA(DisplayName = "Walking"),
	Sprinting UMETA(DisplayName = "Sprinting"),
	Jump UMETA(DisplayName = "Jump"),
	Falling UMETA(DisplayName = "Falling"),
};