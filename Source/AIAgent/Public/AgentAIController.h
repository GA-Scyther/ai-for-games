// AgentAIController.h
// GAP5505 AI for Games - Week 2 Session 4 (version 5)
// Patrols along YOUR A* path with steering. NEW: the path is smoothed before it is followed.
// (If your class is called AMyAIController, keep your name and file names, and copy the contents.)

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "AgentAIController.generated.h"

class UPatrolRouteComponent;
class USteeringComponent;
class AGridPathfinder;

UCLASS()
class AAgentAIController : public AAIController
{
    GENERATED_BODY()

public:
    AAgentAIController();
    virtual void Tick(float DeltaSeconds) override;

protected:
    virtual void OnPossess(APawn* InPawn) override;

    UPROPERTY(EditAnywhere, Category = "AI|Patrol")
    float MinWaitTime = 1.5f;

    UPROPERTY(EditAnywhere, Category = "AI|Patrol")
    float MaxWaitTime = 4.f;

    // Switch to the next waypoint when this close (cm). Bigger = rounder corners.
    UPROPERTY(EditAnywhere, Category = "AI|Path")
    float WaypointRadius = 80.f;

    UPROPERTY(EditAnywhere, Category = "AI|Path")
    bool bDrawPath = true;

    // NEW (version 5): smooth the A* path before following it
    UPROPERTY(EditAnywhere, Category = "AI|Smoothing")
    bool bSmoothPath = true;

    // Half the agent's width, for line-of-sight checks. Keep it below half a grid cell.
    UPROPERTY(EditAnywhere, Category = "AI|Smoothing", meta = (ClampMin = "0.0"))
    float AgentRadius = 40.f;

    // 0 = off. 1 or 2 rounds the corners a little more.
    UPROPERTY(EditAnywhere, Category = "AI|Smoothing", meta = (ClampMin = "0", ClampMax = "4"))
    int32 ChaikinIterations = 0;

private:
    void MoveToNextPoint();
    void ArrivedAtPatrolPoint();
    void ShowMessage(const FString& Text, const FColor& Color) const;

    UPROPERTY()
    TObjectPtr<UPatrolRouteComponent> Route;

    UPROPERTY()
    TObjectPtr<USteeringComponent> Steering;

    UPROPERTY()
    TObjectPtr<AGridPathfinder> Grid;

    TArray<FVector> Path;
    TArray<FVector> RawPath;   // the unsmoothed A* path, drawn for comparison
    int32 PathIndex = 0;
    bool bFollowingPath = false;

    FTimerHandle PatrolTimer;
    int32 CurrentIndex = 0;
};
