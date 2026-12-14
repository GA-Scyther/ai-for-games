// AgentAIController.cpp
// GAP5505 AI for Games - Week 2 Session 4 (version 5): changes are marked NEW

#include "AgentAIController.h"
#include "GridPathfinder.h"
#include "PathSmoother.h"
#include "PatrolRouteComponent.h"
#include "SteeringComponent.h"

#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "TimerManager.h"

AAgentAIController::AAgentAIController()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AAgentAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    Route = InPawn->FindComponentByClass<UPatrolRouteComponent>();
    Steering = InPawn->FindComponentByClass<USteeringComponent>();

    if (!Steering)
    {
        ShowMessage(FString::Printf(TEXT("%s has no Steering component"), *InPawn->GetName()), FColor::Red);
        return;
    }
    if (!Route || Route->PatrolPoints.Num() == 0)
    {
        ShowMessage(FString::Printf(TEXT("%s has no patrol points"), *InPawn->GetName()), FColor::Red);
        return;
    }

    // Start a moment later: the level (and the grid) must be ready first
    GetWorldTimerManager().SetTimer(PatrolTimer, this, &AAgentAIController::MoveToNextPoint, 0.5f, false);
}

void AAgentAIController::MoveToNextPoint()
{
    if (!Grid)
    {
        TActorIterator<AGridPathfinder> It(GetWorld());
        Grid = It ? *It : nullptr;
        if (!Grid)
        {
            ShowMessage(TEXT("No GridPathfinder in the level"), FColor::Red);
            return;
        }
    }

    AActor* Target = Route->PatrolPoints[CurrentIndex].Get();
    if (!Target || !GetPawn())
    {
        return;
    }

    RawPath = Grid->FindPath(GetPawn()->GetActorLocation(), Target->GetActorLocation());
    Path = RawPath;

    // NEW (version 5): string pulling, then optional corner cutting
    if (bSmoothPath && Path.Num() > 2)
    {
        Path = FPathSmoother::SmoothPath(*Grid, Path, AgentRadius);
        Path = FPathSmoother::ChaikinSmooth(*Grid, Path, ChaikinIterations, AgentRadius);
        UE_LOG(LogTemp, Display, TEXT("[%s] Path smoothed: %d -> %d points"), *GetPawn()->GetName(), RawPath.Num(), Path.Num());
    }

    if (Path.Num() == 0)
    {
        ShowMessage(FString::Printf(TEXT("No path to %s: skipping it"), *Target->GetName()), FColor::Orange);
        CurrentIndex = (CurrentIndex + 1) % Route->PatrolPoints.Num();
        GetWorldTimerManager().SetTimer(PatrolTimer, this, &AAgentAIController::MoveToNextPoint, 1.f, false);
        return;
    }

    PathIndex = Path.Num() > 1 ? 1 : 0;   // Path[0] is the cell we stand in
    bFollowingPath = true;
}

void AAgentAIController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    APawn* MyPawn = GetPawn();
    if (!bFollowingPath || !MyPawn || !Steering || Steering->IsTesting())
    {
        return;   // nothing to do, or a steering test is running
    }

    const bool bLastWaypoint = (PathIndex == Path.Num() - 1);

    if (bLastWaypoint)
    {
        // Last point: ARRIVE (slow down and stop on it)
        Steering->ArriveAt(Path[PathIndex]);
        if (Steering->HasArrived())
        {
            bFollowingPath = false;
            Steering->StopMoving();
            ArrivedAtPatrolPoint();
            return;
        }
    }
    else
    {
        // Any other point: SEEK it, and move on once we are close
        FVector ToWaypoint = Path[PathIndex] - MyPawn->GetActorLocation();
        ToWaypoint.Z = 0.f;
        if (ToWaypoint.Size() < WaypointRadius)
        {
            ++PathIndex;
        }
        else
        {
            Steering->SeekTo(Path[PathIndex]);
        }
    }

    if (bDrawPath)
    {
        // NEW (version 5): the raw A* path in grey, under the smoothed path in cyan
        for (int32 i = 0; bSmoothPath && i + 1 < RawPath.Num(); ++i)
        {
            DrawDebugLine(GetWorld(), RawPath[i] + FVector(0, 0, 10.f), RawPath[i + 1] + FVector(0, 0, 10.f), FColor(120, 120, 120), false, -1.f, 0, 1.5f);
        }
        for (int32 i = PathIndex; i + 1 < Path.Num(); ++i)
        {
            DrawDebugLine(GetWorld(), Path[i] + FVector(0, 0, 20.f), Path[i + 1] + FVector(0, 0, 20.f), FColor::Cyan, false, -1.f, 0, 3.f);
        }
        DrawDebugSphere(GetWorld(), Path[PathIndex] + FVector(0, 0, 20.f), 15.f, 8, FColor::Yellow, false, -1.f);
    }
}

void AAgentAIController::ArrivedAtPatrolPoint()
{
    CurrentIndex = (CurrentIndex + 1) % Route->PatrolPoints.Num();
    const float Wait = FMath::FRandRange(MinWaitTime, MaxWaitTime);
    GetWorldTimerManager().SetTimer(PatrolTimer, this, &AAgentAIController::MoveToNextPoint, Wait, false);
}

void AAgentAIController::ShowMessage(const FString& Text, const FColor& Color) const
{
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, Color, Text);
    }
    UE_LOG(LogTemp, Warning, TEXT("%s"), *Text);
}
