// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Volume.h"
#include "NavGridVolume.generated.h"

/**
 * 
 */

UCLASS()
class AIAGENT_API ANavGridVolume : public AVolume
{
	GENERATED_BODY()

public:
	// NavGrid data
	TArray<bool> NavGrid;

	// Calculated size X and Y
	int SizeX;
	int SizeY;

	// In cm
	UPROPERTY(EditInstanceOnly, Category = "Nav Grid")
	float GridSize = 100.f;
		
	// In cm
	UPROPERTY(EditInstanceOnly, Category = "Nav Grid")
	float TotalSize = 4000.f;

	// In cm
	UPROPERTY(EditInstanceOnly, Category = "Nav Grid")
	float NavHeight = 200.f;

	// In cm
	UPROPERTY(EditInstanceOnly, Category = "Nav Grid")
	float SkinSize = 1.f;

	UPROPERTY(EditInstanceOnly, Category = "Nav Grid")
	TEnumAsByte<ECollisionChannel> CollisionChannel = ECollisionChannel::ECC_Visibility;


	UFUNCTION(Category = "Nav Grid", CallInEditor)
	void GenerateNavGrid();

	UFUNCTION(Category = "Nav Grid", CallInEditor)
	void DrawDebug();

	bool GetTile(int, int);

	int GlobalToIndex(FVector);

	FVector IndexToGlobal(int);

private:

};
