// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NavGridVolume.h"
#include "NavGridPathfindingComponent.generated.h"


//UCLASS( ClassGroup=(Pathfinding), meta=(BlueprintSpawnableComponent) )
UCLASS()
class AIAGENT_API UNavGridPathfindingComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UNavGridPathfindingComponent();

	UPROPERTY(EditAnywhere, Category = "Pathfinding")
	ANavGridVolume* NavGrid;

	UPROPERTY(EditAnywhere, Category = "Pathfinding")
	bool bShowDebug;


	// Returns array of positions from start to end
	virtual TArray<FVector> GetPath(FVector Start, FVector End);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
