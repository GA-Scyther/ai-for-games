#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "AgentAIController.generated.h"


class UPatrolRouteComponent;

UCLASS()
class AAgentAIController : public AAIController
{
	GENERATED_BODY()

protected:
	// Called when this brain takes control of a body.
	virtual void OnPossess(APawn* InPawn) override;

	// Called by Unreal when a MoveTo request finishes (success or failure).
	virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
		override;

	// Shortest and longest pause at each patrol point (seconds). Random in between.
	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float MinWaitTime = 1.5f;
	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float MaxWaitTime = 4.f;

	// Walking pace while patrolling (the template character runs at about 500).
	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float PatrolSpeed = 180.f;
	// How close counts as "arrived" (cm).
	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float AcceptanceRadius = 50.f;

	//UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	//TObjectPtr<APawn> Player;

private:
	void MoveToNextPoint();
	void LookAroundRandomly();
	void IncrementIndex();
	void ShowMessage(const FString& Text, const FColor& Color) const;

	UPROPERTY()
	TObjectPtr<UPatrolRouteComponent> Route;
	FTimerHandle PatrolTimer;
	int32 CurrentIndex = 0;
	bool bReverse = false;
};
