// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NavGridPathfindingComponent.h"
#include "NavGridAStarPathfindingComponent.generated.h"

/**
 * 
 */

UCLASS(ClassGroup = (Pathfinding), meta = (BlueprintSpawnableComponent))
class AIAGENT_API UNavGridAStarPathfindingComponent : public UNavGridPathfindingComponent
{
	GENERATED_BODY()
	
public:
	virtual TArray<FVector> GetPath(FVector Start, FVector End) override;

	// Debugging Functions
	UPROPERTY(EditInstanceOnly, Category = "Nav Grid")
	TObjectPtr<AActor> StartPoint;
	UPROPERTY(EditInstanceOnly, Category = "Nav Grid")
	TObjectPtr<AActor> EndPoint;

	UFUNCTION(Category = "Nav Grid", CallInEditor)
	void VisualisePath();

private:

	TArray<int> OpenSet;
	TMap<int, int> CameFrom;

	TMap<int, int> GScore;
	TMap<int, int> FScore;


	int Heuristic(int, int);


	int GetLowestScore();
	TArray<FVector> ReconstructPath(int Current);

	void CheckNeighbour(int Index, int NeighbourIndex, int End);
};
