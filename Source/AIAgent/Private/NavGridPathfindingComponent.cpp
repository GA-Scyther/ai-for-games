// Fill out your copyright notice in the Description page of Project Settings.


#include "NavGridPathfindingComponent.h"

// Sets default values for this component's properties
UNavGridPathfindingComponent::UNavGridPathfindingComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

// Returns Straight Line Path (Just as a backup)
TArray<FVector> UNavGridPathfindingComponent::GetPath(FVector Start, FVector End)
{
	TArray<FVector> OutputPath;

	OutputPath.Add(Start);
	OutputPath.Add(End);

	return OutputPath;
}

// Called when the game starts
void UNavGridPathfindingComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UNavGridPathfindingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

