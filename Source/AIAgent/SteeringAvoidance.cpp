// SteeringAvoidance.cpp
// GAP5505 AI for Games - Week 2 Session 4: Local Avoidance (starter): TODO 3 and TODO 4 are yours
// More functions of USteeringComponent. C++ lets one class be split over several .cpp files.

#include "SteeringComponent.h"

#include "CollisionQueryParams.h"
#include "DrawDebugHelpers.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"

// ============================================================================
// SEPARATION: push away from every agent inside SeparationRadius.
// The closer the neighbour, the stronger the push: strength = 1 - distance / radius.
// ============================================================================

FVector USteeringComponent::Separation()
{
    const FVector MyPosition = GetPosition();

    // 1. Find nearby pawns with one sphere overlap
    TArray<FOverlapResult> Overlaps;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SteeringSeparation), false, GetOwner());
    GetWorld()->OverlapMultiByObjectType(Overlaps, MyPosition, FQuat::Identity,
        FCollisionObjectQueryParams(ECC_Pawn), FCollisionShape::MakeSphere(SeparationRadius), Params);

    FVector Push = FVector::ZeroVector;
    TSet<const AActor*> AlreadyCounted;   // a character can be found twice (capsule and mesh)

    for (const FOverlapResult& Overlap : Overlaps)
    {
        const APawn* Other = Cast<APawn>(Overlap.GetActor());
        if (!Other || Other == GetOwner() || AlreadyCounted.Contains(Other))
        {
            continue;
        }
        if (Other->IsPlayerControlled() && !bSeparateFromPlayer)
        {
            continue;
        }
        AlreadyCounted.Add(Other);

        // TODO 3: separation from this neighbour
        //  a) Away = MyPosition - Other->GetActorLocation(), with Away.Z = 0
        //  b) Distance = Away.Size(). Skip this neighbour (continue) if Distance >= SeparationRadius.
        //  c) If Distance < 1 (exactly on top of us), use a random direction instead (FMath::FRandRange).
        //  d) Strength = 1 - Distance / SeparationRadius   (1 when touching, 0 at the edge)
        //  e) Push += Away.GetSafeNormal() * Strength

        // a
        FVector Away = MyPosition - Other->GetActorLocation();
        Away.Z = 0;

        // b
        float Distance = Away.Size();
        if (Distance >= SeparationRadius) continue;
        // c?
        if (Distance < 1)
        {
            Away.X = FMath::FRand();
            Away.Y = FMath::FRand();
        }
        // d
        float Strength = 1 - Distance / SeparationRadius;
        Push += Away.GetSafeNormal() * Strength;
    }

    // 4. Turn it into a force
    return Push * MaxForce;
}

// ============================================================================
// OBSTACLE AVOIDANCE with three feelers (line traces) ahead of the agent.
// A feeler that hits pushes along the wall's normal; the earlier the hit, the stronger the push.
// ============================================================================

FVector USteeringComponent::AvoidObstacles()
{
    LastFeelers.Reset();

    const FVector Start = GetPosition();
    const FVector Forward = Velocity.IsNearlyZero() ? GetOwner()->GetActorForwardVector().GetSafeNormal2D() : Velocity.GetSafeNormal2D();

    // Feelers are longer when we move fast: we need to see further ahead
    const float SpeedFactor = FMath::Max(Velocity.Size() / MaxSpeed, 0.3f);
    const float CentreLength = FeelerLength * SpeedFactor;
    const float SideLength = CentreLength * 0.7f;

    // Only level geometry, not characters (Separation handles those)
    FCollisionObjectQueryParams ObstacleTypes;
    ObstacleTypes.AddObjectTypesToQuery(ECC_WorldStatic);
    ObstacleTypes.AddObjectTypesToQuery(ECC_WorldDynamic);
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SteeringFeelers), false, GetOwner());

    const FVector Directions[3] = {
        Forward,                                                  // 0: centre
        Forward.RotateAngleAxis(-FeelerAngle, FVector::UpVector), // 1: left
        Forward.RotateAngleAxis(FeelerAngle, FVector::UpVector)   // 2: right
    };
    const float Lengths[3] = { CentreLength, SideLength, SideLength };

    FVector Push = FVector::ZeroVector;
    float HitFraction[3] = { 1.f, 1.f, 1.f };   // 1 = no hit; 0.2 = hit at 20% of the feeler

    for (int32 i = 0; i < 3; ++i)
    {
        const FVector End = Start + Directions[i] * Lengths[i];
        FHitResult Hit;
        const bool bHit = GetWorld()->LineTraceSingleByObjectType(Hit, Start, End, ObstacleTypes, Params);
        LastFeelers.Add({ Start, bHit ? Hit.ImpactPoint : End, bHit });

        if (bHit)
        {
            HitFraction[i] = Hit.Time;   // 0 = hit right in front of us, 1 = at the tip of the feeler

            // TODO 4: push away from the wall
            //  a) Normal = Hit.ImpactNormal, with Normal.Z = 0 (the wall's "outwards" direction)
            //  b) Strength = 1 - Hit.Time   (hit early = push hard)
            //  c) Push += Normal.GetSafeNormal() * Strength

            // a
            FVector Normal = Hit.ImpactNormal;
            Normal.Z = 0;

            // b
            float Strength = 1 - Hit.Time;

            // c
            Push += Normal.GetSafeNormal() * Strength;

        }
    }

    // Head-on problem: a wall straight ahead pushes straight BACK, so we only brake and never turn.
    // Fix: if the centre feeler hits a wall almost head-on, also push sideways towards the side with more room.
    if (HitFraction[0] < 1.f)
    {
        const FVector Right(-Forward.Y, Forward.X, 0.f);   // in Unreal, +Y is to the right of +X
        const float RoomOnRight = HitFraction[2];
        const float RoomOnLeft = HitFraction[1];
        const float Sideways = (RoomOnRight >= RoomOnLeft) ? 1.f : -1.f;
        if (FVector::DotProduct(Push.GetSafeNormal(), Forward) < -0.9f)
        {
            Push += Right * Sideways * (1.f - HitFraction[0]);
        }
    }

    return Push * MaxForce;
}

// ============================================================================
// Debug drawing for avoidance
// ============================================================================

void USteeringComponent::DrawAvoidanceDebug() const
{
    UWorld* World = GetWorld();
    const FVector Pos = GetPosition();
    const FVector Up(0.f, 0.f, 60.f);

    // Feelers: white = clear, red = hit something
    for (const FSteeringFeeler& Feeler : LastFeelers)
    {
        DrawDebugLine(World, Feeler.Start, Feeler.End, Feeler.bHit ? FColor::Red : FColor::White, false, -1.f, 0, 2.f);
        if (Feeler.bHit)
        {
            DrawDebugPoint(World, Feeler.End, 12.f, FColor::Red, false, -1.f);
        }
    }

    // Separation: yellow circle (radius) and a yellow line (the push)
    if (bUseSeparation)
    {
        DrawDebugCircle(World, Pos, SeparationRadius, 32, FColor(255, 220, 0), false, -1.f, 0, 1.f,
            FVector(1, 0, 0), FVector(0, 1, 0), false);
        DrawDebugLine(World, Pos + Up, Pos + Up + LastSeparation * SeparationWeight * 0.5f, FColor::Yellow, false, -1.f, 0, 3.f);
    }

    // Obstacle push: magenta line
    if (!LastAvoidance.IsNearlyZero())
    {
        DrawDebugLine(World, Pos + Up, Pos + Up + LastAvoidance * AvoidanceWeight * 0.5f, FColor::Magenta, false, -1.f, 0, 3.f);
    }
}
