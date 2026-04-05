// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PCGLevelGenerator.generated.h"

UENUM(BlueprintType)
enum class ETraversalState : uint8
{
	Ground UMETA(DisplayName = "Ground"),
	Ledge UMETA(DisplayName = "Ledge"),
	LedgeSide UMETA(DisplayName = "LedgeSide")
};

UCLASS()
class PROJECT_S_API APCGLevelGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APCGLevelGenerator();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PCG|Platform")
	TSubclassOf<AActor> PlatformClass;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PCG|Platform")
	FVector PlatformExtent = FVector(200.f, 200.f, 50.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PCG")
	TSubclassOf<AActor> LeadgeClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PCG")
	TSubclassOf<AActor> LedgeSideClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PCG")
	TSubclassOf<AActor> GoalClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PCG")
	float LevelTotalHeight = 5000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PCG")
	ETraversalState CurentTraversalState;

	UPROPERTY(EditAnywhere, Category = "PCG")
	int32 Seed = 12345;

	UPROPERTY(VisibleAnywhere, Category = "PCG")
	FVector2D LastMoveDirection = FVector2D(1.f, 0.f);

	UFUNCTION(BlueprintCallable, Category = "PCG")
	void GenerateLevel();

	UFUNCTION(BlueprintCallable, Category = "PCG")
	void GenerateNewLevel();

	AActor* SpawnPlatformAtTop(const FVector& TopLocation, const FRotator& Rotation);

	void SpawnStart();

	void SpawnGroundToLedge();

	void SpawnLedgeSide();

	void SpawnRest();

	void SpawnGoal();

	FVector CurrentAnchorPoint = FVector::ZeroVector;

	FRotator ledgRotate = FRotator::ZeroRotator;

	FRandomStream RandomStream;

	bool bLastWasRest = false;

protected:
	FVector2D GetNextDirection(bool bForceSideTurnOnly = false);
	FVector GetSnappedOffset(const FVector2D& Dir, float Distance, float ZOffset) const;
	void CommitSpawn(const FVector& NewTop, const FVector2D& NewDir);

	TArray<AActor*> SpawnedPlatformsPreviousRound;
	TArray<AActor*> SpawnedPlatformsCurrentRound;

};
