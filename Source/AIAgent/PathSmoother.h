// PathSmoother.h
// GAP5505 AI for Games - Week 2 Session 4: Path Smoothing
// Turns a jagged grid path into a shorter, more natural one.
// Plain C++ (no UCLASS): just functions that read your grid.

#pragma once

#include "CoreMinimal.h"

class AGridPathfinder;

struct FPathSmoother
{
    // Can an agent of this radius walk in a straight line from From to To without touching a blocked cell?
    static bool HasLineOfSight(const AGridPathfinder& Grid, const FVector& From, const FVector& To, float AgentRadius);

    // String pulling: keep only the corners you really need.
    // From each kept point, go as far along the path as you can still see; keep the last visible point.
    static TArray<FVector> SmoothPath(const AGridPathfinder& Grid, const TArray<FVector>& Path, float AgentRadius);

    // Chaikin corner cutting: replace every corner with two points 1/4 and 3/4 along each segment.
    // Each iteration makes the path rounder. An iteration is skipped if it would cut through a wall.
    static TArray<FVector> ChaikinSmooth(const AGridPathfinder& Grid, const TArray<FVector>& Path, int32 Iterations, float AgentRadius);
};
