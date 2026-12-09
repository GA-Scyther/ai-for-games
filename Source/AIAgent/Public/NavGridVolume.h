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
	TArray<bool> NavGrid;

	// In cm
	UPROPERTY(EditAnywhere, Category = "Nav Grid")
	float GridSize = 100.f;
		
	// In cm
	UPROPERTY(EditAnywhere, Category = "Nav Grid")
	float TotalSize = 4000.f;

	// In cm
	UPROPERTY(EditAnywhere, Category = "Nav Grid")
	float NavHeight = 200.f;

	// In cm
	UPROPERTY(EditAnywhere, Category = "Nav Grid")
	float SkinSize = 1.f;

	UFUNCTION(Category = "Nav Grid", CallInEditor)
	void GenerateNavGrid();

	UFUNCTION(Category = "Nav Grid", CallInEditor)
	void DrawDebug();

	UPROPERTY(EditAnywhere, Category = "Nav Grid")
	TEnumAsByte<ECollisionChannel> CollisionChannel = ECollisionChannel::ECC_Visibility;

private:
};
