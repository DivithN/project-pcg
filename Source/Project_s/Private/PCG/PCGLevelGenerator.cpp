// Fill out your copyright notice in the Description page of Project Settings.


#include "PCG/PCGLevelGenerator.h"

// Sets default values
APCGLevelGenerator::APCGLevelGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void APCGLevelGenerator::BeginPlay()
{
	Super::BeginPlay();

	RandomStream.Initialize(Seed);

	GenerateLevel();
}

// Called every frame
void APCGLevelGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APCGLevelGenerator::GenerateLevel()
{

	//CurrentAnchorPoint = GetActorLocation();
	CurentTraversalState = ETraversalState::Ground;


	SpawnStart();

	int NumSteps = FMath::CeilToInt(LevelTotalHeight / 300.f);


	for (int32 i = 0; i < NumSteps; i++)
	{
		if (bLastWasRest)
		{
			SpawnLedgeSide();
			continue;
		}

		int32 Choice = RandomStream.RandRange(0, 2);

		switch (Choice)
		{
		case 0:
			SpawnGroundToLedge();
			break;

		case 1:
			SpawnLedgeSide();
			break;

		case 2:
			SpawnRest();
			break;
		}
	}

	SpawnGoal();
}

void APCGLevelGenerator::GenerateNewLevel()
{
	for (AActor* Actor : SpawnedPlatformsPreviousRound)
	{
		if (Actor)
		{
			Actor->Destroy();
		}
	}
	SpawnedPlatformsPreviousRound = SpawnedPlatformsCurrentRound;
	SpawnedPlatformsCurrentRound.Empty();
	RandomStream.GenerateNewSeed();

	LevelTotalHeight += 1000.f;
	GenerateLevel();
}

AActor* APCGLevelGenerator::SpawnPlatformAtTop(const FVector& TopLocation, const FRotator& Rotation)
{
	if (!PlatformClass) return nullptr;
	if (!LeadgeClass) return nullptr;
	if (!LedgeSideClass) return nullptr;

	FActorSpawnParameters Params;
	AActor* Platform = nullptr;
	switch (CurentTraversalState)
	{
	case ETraversalState::Ground:
		Platform = GetWorld()->SpawnActor<AActor>(
			PlatformClass,
			TopLocation,
			FRotator::ZeroRotator,
			Params
		);
		break;
	case ETraversalState::Ledge:
		Platform = GetWorld()->SpawnActor<AActor>(
			LeadgeClass,
			TopLocation,
			FRotator::ZeroRotator,
			Params
		);
		break;
	case ETraversalState::LedgeSide:
		Platform = GetWorld()->SpawnActor<AActor>(
			LedgeSideClass,
			TopLocation,
			FRotator::ZeroRotator,
			Params
		);
		break;
	}
	if (Platform && ((CurentTraversalState == ETraversalState::Ledge) || (CurentTraversalState == ETraversalState::LedgeSide)))
	{
		//Platform->SetActorScale3D(Scale);
		Platform->SetActorRotation(Rotation);
	}

	SpawnedPlatformsCurrentRound.Add(Platform);

	//CurentTraversalState = ETraversalState::Ledge;

	return Platform;
}

void APCGLevelGenerator::SpawnStart()
{
	//FVector Scale = FVector(3.f, 3.f, 1.f);
	FRotator Rotation = FRotator::ZeroRotator;

	AActor* Platform = SpawnPlatformAtTop(CurrentAnchorPoint, Rotation);

	CurentTraversalState = ETraversalState::Ground;
}

void APCGLevelGenerator::SpawnGroundToLedge()
{
	float Distance = RandomStream.FRandRange(450.f, 650.f);
	float Z = RandomStream.FRandRange(200.f, 300.f);

	if (CurentTraversalState == ETraversalState::Ledge)
	{
		Z += 700.f;
	}

	FVector2D NewDir = GetNextDirection();
	FVector NewTop = CurrentAnchorPoint + GetSnappedOffset(NewDir, Distance, Z);

	CurentTraversalState = ETraversalState::Ground;
	SpawnPlatformAtTop(NewTop, FRotator::ZeroRotator);

	bLastWasRest = false;
	CommitSpawn(NewTop, NewDir);
}

void APCGLevelGenerator::SpawnLedgeSide()
{
	bool bForceSideTurnOnly = bLastWasRest;

	float Distance = 0.f;
	if (bForceSideTurnOnly)
	{
		Distance = RandomStream.FRandRange(100.f, 150.f);
	}
	else
	{
		Distance = RandomStream.FRandRange(450.f, 500.f);
	}

	FVector2D NewDir = GetNextDirection(bForceSideTurnOnly);
	FVector NewTop = CurrentAnchorPoint + GetSnappedOffset(NewDir, Distance, 0.f);

	FRotator Rotation = ledgRotate;
	if (CurentTraversalState == ETraversalState::Ground)
	{
		FVector LookDirection = (CurrentAnchorPoint - NewTop).GetSafeNormal();
		Rotation = LookDirection.Rotation();
	}

	ledgRotate = Rotation;
	CurentTraversalState = ETraversalState::Ledge;

	SpawnPlatformAtTop(NewTop, Rotation);

	bLastWasRest = false;
	CommitSpawn(NewTop, NewDir);
}

void APCGLevelGenerator::SpawnRest()
{
	float Distance = RandomStream.FRandRange(450.f, 500.f);
	float ZOffset = (CurentTraversalState == ETraversalState::Ledge) ? 700.f : 0.f;

	FVector2D NewDir = GetNextDirection();
	FVector NewTop = CurrentAnchorPoint + GetSnappedOffset(NewDir, Distance, ZOffset);

	FRotator Rotation = ledgRotate;
	if (CurentTraversalState == ETraversalState::Ground || CurentTraversalState == ETraversalState::Ledge)
	{
		FVector LookDirection = (CurrentAnchorPoint - NewTop).GetSafeNormal();
		Rotation = FRotator(0.f, LookDirection.Rotation().Yaw, 0.f);
	}

	ledgRotate = Rotation;
	CurentTraversalState = ETraversalState::LedgeSide;

	bLastWasRest = true;

	SpawnPlatformAtTop(NewTop, Rotation);
	CommitSpawn(NewTop, NewDir);
}

void APCGLevelGenerator::SpawnGoal()
{
	if (!GoalClass) return;

	if (bLastWasRest)
	{
		SpawnLedgeSide();
	}

	float Distance = RandomStream.FRandRange(450.f, 500.f);
	FVector2D NewDir = GetNextDirection();

	FVector NewTop = FVector::ZeroVector;

	if (CurentTraversalState == ETraversalState::Ledge)
	{
		NewTop = CurrentAnchorPoint + GetSnappedOffset(NewDir, Distance, 700.f);
	}
	else 
	{
		NewTop = CurrentAnchorPoint + GetSnappedOffset(NewDir, Distance, 0.f);
	}
	AActor* Goal = GetWorld()->SpawnActor<AActor>(
		GoalClass,
		NewTop,
		ledgRotate,
		FActorSpawnParameters()
	);

	CommitSpawn(NewTop, NewDir);
}


FVector2D APCGLevelGenerator::GetNextDirection(bool bForceSideTurnOnly)
{
	FVector2D NewDir = LastMoveDirection;


	int32 TurnChoice = 0;

	if (bForceSideTurnOnly)
	{
		TurnChoice = RandomStream.RandRange(1, 2);
	}
	else
	{
		TurnChoice = RandomStream.RandRange(0, 2);
	}

	if (TurnChoice == 1)
	{
		NewDir = FVector2D(-LastMoveDirection.Y, LastMoveDirection.X);
	}
	else if (TurnChoice == 2)
	{
		NewDir = FVector2D(LastMoveDirection.Y, -LastMoveDirection.X);
	}

	return NewDir;
}

FVector APCGLevelGenerator::GetSnappedOffset(const FVector2D& Dir, float Distance, float ZOffset) const
{
	float X = Dir.X * (Distance + PlatformExtent.X);
	float Y = Dir.Y * (Distance + PlatformExtent.Y);

	float RoundX = FMath::RoundToFloat(X / 100.f) * 100.f;
	float RoundY = FMath::RoundToFloat(Y / 100.f) * 100.f;
	float RoundZ = FMath::RoundToFloat(ZOffset / 100.f) * 100.f;

	return FVector(RoundX, RoundY, RoundZ);
}

void APCGLevelGenerator::CommitSpawn(const FVector& NewTop, const FVector2D& NewDir)
{
	CurrentAnchorPoint = NewTop;
	LastMoveDirection = NewDir;
}
