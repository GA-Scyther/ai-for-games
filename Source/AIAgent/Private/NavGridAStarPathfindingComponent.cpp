// Fill out your copyright notice in the Description page of Project Settings.


#include "NavGridAStarPathfindingComponent.h"
#include "DrawDebugHelpers.h"

// Returns Straight Line Path (Just as a backup)
TArray<FVector> UNavGridAStarPathfindingComponent::GetPath(FVector Start, FVector End)
{

	// Open Set for nodes to search
	int StartIndex = NavGrid->GlobalToIndex(Start);
	int EndIndex = NavGrid->GlobalToIndex(End);

	//TArray<int> OpenSet;
	OpenSet.Empty();
	OpenSet.Add(StartIndex);

	// Map of nodes containing previous node
	//TMap<int, int> CameFrom;
	CameFrom.Empty();

	//TMap<int, int> GScore;
	GScore.Empty();
	GScore.Add(StartIndex, 0);

	//TMap<int, int> FScore;
	FScore.Empty();
	FScore.Add(StartIndex, Heuristic(StartIndex, EndIndex));


	// While OpenSet is not empty
	while (!OpenSet.IsEmpty())
	{
		int Current = GetLowestScore();

		if (Current == EndIndex)
		{
			return ReconstructPath(Current);
		}

		OpenSet.Remove(Current);
		// X + 1
		CheckNeighbour(Current, Current + 1, EndIndex);
		// X - 1
		CheckNeighbour(Current, Current + 1, EndIndex);
		// Y + 1
		CheckNeighbour(Current, Current + NavGrid->SizeX, EndIndex);
		// Y - 1
		CheckNeighbour(Current, Current - NavGrid->SizeX, EndIndex);
	}

	// Failure
	TArray<FVector> OutputPath;
	OutputPath.Add(Start);
	return OutputPath;
}

void UNavGridAStarPathfindingComponent::VisualisePath()
{
	TArray<FVector> Path = GetPath(StartPoint->GetActorLocation(), EndPoint->GetActorLocation());

	for (int32 Index = 0; Index != Path.Num()-1; ++Index)
	{
		DrawDebugLine(GetWorld(), Path[Index], Path[Index+1], FColor::Yellow, false, 5.f);
	}
}




int UNavGridAStarPathfindingComponent::Heuristic(int N, int End)
{
	return FVector::Distance(NavGrid->IndexToGlobal(N), NavGrid->IndexToGlobal(End));
}

int UNavGridAStarPathfindingComponent::GetLowestScore()
{
	int LowestScore = INFINITY;
	int LowestIndex = -1;

	for (int i = 0; i < OpenSet.Num(); i++)
	{
		if (FScore[OpenSet[i]] < LowestScore)
		{
			LowestScore = FScore[OpenSet[i]];
			LowestIndex = i;
		}
	}

	return LowestIndex;
}

TArray<FVector> UNavGridAStarPathfindingComponent::ReconstructPath(int Current)
{
	TArray<FVector> Path;

	while (CameFrom.Contains(Current))
	{
		Current = CameFrom[Current];
		Path.Insert(NavGrid->IndexToGlobal(Current), 0);
	}

	return Path;
}

void UNavGridAStarPathfindingComponent::CheckNeighbour(int Index, int NeighbourIndex, int End)
{
	// +1 Should be swapped to edge score, but since we are just checking neighbours on a set sized grid 1 works
	int TenativeGScore = GScore[Index] + 1;


	if (TenativeGScore < GScore[NeighbourIndex])
	{
		CameFrom[NeighbourIndex] = Index;
		GScore[NeighbourIndex] = TenativeGScore;
		FScore[NeighbourIndex] = TenativeGScore + Heuristic(NeighbourIndex, End);

		if (!OpenSet.Contains(NeighbourIndex))
		{
			OpenSet.Add(NeighbourIndex);
		}
	}
}
