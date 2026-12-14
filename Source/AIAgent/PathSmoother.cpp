// PathSmoother.cpp
// GAP5505 AI for Games - Week 2 Session 4 (starter): TODO 1 and TODO 2 are yours. Chaikin is done for you.

#include "PathSmoother.h"
#include "GridPathfinder.h"

// ============================================================================
// Line of sight on the grid
// ============================================================================

bool FPathSmoother::HasLineOfSight(const AGridPathfinder& Grid, const FVector& From, const FVector& To, float AgentRadius)
{
    FVector Direction = To - From;
    Direction.Z = 0.f;
    const float Length = Direction.Size();
    if (Length < KINDA_SMALL_NUMBER)
    {
        return Grid.IsWalkableAt(From);
    }
    Direction /= Length;

    // A sideways vector: we also test the agent's left and right edges, because the agent has width
    const FVector Side(-Direction.Y, Direction.X, 0.f);

    // Walk along the line in small steps (a quarter of a cell) and test every sample
    const float Step = Grid.CellSize * 0.25f;
    const int32 NumSteps = FMath::CeilToInt(Length / Step);

    for (int32 i = 0; i <= NumSteps; ++i)
    {
        // TODO 1: line of sight
        //  a) Sample = From + Direction * (how far along we are: i * Step, but never more than Length)
        //  b) If the Sample is not walkable, OR Sample + Side * AgentRadius is not walkable,
        //     OR Sample - Side * AgentRadius is not walkable: return false.
        //  Use Grid.IsWalkableAt(Position) and FMath::Min(A, B).
        
        // a
        FVector Sample = From + Direction * FMath::Min(i * Step, Length);
        //if (Grid.IsWalkableAt(Sample)) return false;
        FVector Strafe = Side * AgentRadius;
        if (!Grid.IsWalkableAt(Sample) || !Grid.IsWalkableAt(Sample + Strafe) || !Grid.IsWalkableAt(Sample - Strafe)) return false;
    }
    return true;
}

// ============================================================================
// String pulling (greedy line-of-sight smoothing)
// ============================================================================

TArray<FVector> FPathSmoother::SmoothPath(const AGridPathfinder& Grid, const TArray<FVector>& Path, float AgentRadius)
{
    if (Path.Num() <= 2)
    {
        return Path;   // nothing to remove
    }

    TArray<FVector> Result;
    Result.Add(Path[0]);   // always keep the start
    int32 Anchor = 0;      // the last point we kept

    for (int32 i = 2; i < Path.Num(); ++i)
    {
        // TODO 2: string pulling
        //  Can Path[Anchor] still see Path[i]? (use HasLineOfSight with Grid and AgentRadius)
        //  If NOT: the point before i (i - 1) is a corner we must keep.
        //          Make it the new Anchor and add Path[Anchor] to Result.
        //  If yes: do nothing, just carry on (the point in between gets skipped).
        //  Until you write this, the 'smoothed' path is just start -> goal, straight through walls!
        if (!HasLineOfSight(Grid, Path[Anchor], Path[i], AgentRadius))
        {
            Result.Add(Path[i-1]);
            Anchor = i-1;
        }
    }

    Result.Add(Path.Last());   // always keep the goal
    return Result;
}

// ============================================================================
// Chaikin corner cutting (optional, for rounder paths)
// ============================================================================

TArray<FVector> FPathSmoother::ChaikinSmooth(const AGridPathfinder& Grid, const TArray<FVector>& Path, int32 Iterations, float AgentRadius)
{
    TArray<FVector> Current = Path;

    for (int32 Iteration = 0; Iteration < Iterations && Current.Num() > 2; ++Iteration)
    {
        TArray<FVector> Next;
        Next.Add(Current[0]);   // keep the start

        for (int32 i = 0; i + 1 < Current.Num(); ++i)
        {
            const FVector& A = Current[i];
            const FVector& B = Current[i + 1];
            const FVector Q = A * 0.75f + B * 0.25f;   // a quarter of the way along
            const FVector R = A * 0.25f + B * 0.75f;   // three quarters of the way along

            if (i > 0)                   { Next.Add(Q); }   // the first segment keeps the real start
            if (i + 2 < Current.Num())   { Next.Add(R); }   // the last segment keeps the real goal
        }
        Next.Add(Current.Last());   // keep the goal

        // Safety check: cutting a corner can clip a wall. If any new segment is blocked, stop here.
        for (int32 i = 0; i + 1 < Next.Num(); ++i)
        {
            if (!HasLineOfSight(Grid, Next[i], Next[i + 1], AgentRadius))
            {
                return Current;
            }
        }
        Current = MoveTemp(Next);
    }
    return Current;
}
