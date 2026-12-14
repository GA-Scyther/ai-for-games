// SteeringComponent.h
// GAP5505 AI for Games - Week 2 Session 3: Steering Behaviours
// Week 2 Session 4 adds local avoidance: Separation and AvoidObstacles (see SteeringAvoidance.cpp).
// Add to your enemy (BP_Enemy). It keeps its own velocity, applies a limited steering force
// each frame, and drives the CharacterMovementComponent with the result.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SteeringComponent.generated.h"

// Pick one in the Details panel to test a behaviour against the PLAYER (overrides patrolling)
UENUM(BlueprintType)
enum class ESteeringTest : uint8
{
    None,
    SeekPlayer,
    FleePlayer,
    ArriveAtPlayer,
    PursuePlayer,
    Wander
};

// Week 2 Session 4: one feeler (a short line trace ahead of the agent), kept for debug drawing
struct FSteeringFeeler
{
    FVector Start;
    FVector End;
    bool bHit;
};

UCLASS(ClassGroup = (AI), meta = (BlueprintSpawnableComponent))
class USteeringComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USteeringComponent();

    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    // ---------- Tuning (this is the agent's "personality") ----------
    UPROPERTY(EditAnywhere, Category = "Steering")
    float MaxSpeed = 300.f;          // cm/s

    UPROPERTY(EditAnywhere, Category = "Steering")
    float MaxForce = 600.f;          // how fast velocity can change (cm/s per second)

    UPROPERTY(EditAnywhere, Category = "Steering|Arrive")
    float SlowingRadius = 300.f;     // start slowing down inside this distance

    UPROPERTY(EditAnywhere, Category = "Steering|Arrive")
    float ArriveTolerance = 25.f;    // close enough to count as arrived

    UPROPERTY(EditAnywhere, Category = "Steering|Flee")
    float PanicDistance = 800.f;     // only flee when the threat is closer than this

    UPROPERTY(EditAnywhere, Category = "Steering|Wander")
    float WanderDistance = 200.f;    // how far ahead the wander circle sits

    UPROPERTY(EditAnywhere, Category = "Steering|Wander")
    float WanderRadius = 100.f;      // size of the wander circle

    UPROPERTY(EditAnywhere, Category = "Steering|Wander")
    float WanderJitter = 180.f;      // degrees per second the target can drift

    UPROPERTY(EditAnywhere, Category = "Steering|Pursue")
    float MaxPredictionTime = 1.5f;  // never predict further ahead than this (seconds)

    // ---------- Week 2 Session 4: local avoidance ----------
    UPROPERTY(EditAnywhere, Category = "Steering|Separation")
    bool bUseSeparation = true;

    UPROPERTY(EditAnywhere, Category = "Steering|Separation")
    float SeparationRadius = 250.f;      // other agents closer than this push us away

    UPROPERTY(EditAnywhere, Category = "Steering|Separation")
    float SeparationWeight = 1.5f;       // how much separation counts in the mix

    UPROPERTY(EditAnywhere, Category = "Steering|Separation")
    bool bSeparateFromPlayer = false;    // usually off: a guard chasing you should not keep its distance

    UPROPERTY(EditAnywhere, Category = "Steering|Obstacles")
    bool bUseObstacleAvoidance = true;

    UPROPERTY(EditAnywhere, Category = "Steering|Obstacles")
    float FeelerLength = 300.f;          // centre feeler length at full speed (shorter when slow)

    UPROPERTY(EditAnywhere, Category = "Steering|Obstacles")
    float FeelerAngle = 30.f;            // degrees: the two side feelers point this far left and right

    UPROPERTY(EditAnywhere, Category = "Steering|Obstacles")
    float AvoidanceWeight = 2.f;         // how much obstacle avoidance counts in the mix

    UPROPERTY(EditAnywhere, Category = "Steering|Test")
    ESteeringTest TestBehaviour = ESteeringTest::None;

    UPROPERTY(EditAnywhere, Category = "Steering|Debug")
    bool bDrawDebug = true;

    // ---------- Commands for an AI controller ----------
    void SeekTo(const FVector& Target);
    void ArriveAt(const FVector& Target);
    void StopMoving();
    bool HasArrived() const;
    bool IsTesting() const { return TestBehaviour != ESteeringTest::None; }

    // ---------- The behaviours: each returns a steering force ----------
    FVector Seek(const FVector& Target);
    FVector Flee(const FVector& Threat);
    FVector Arrive(const FVector& Target);
    FVector Wander(float DeltaTime);
    FVector Pursue(const AActor* Quarry);

    // ---------- Week 2 Session 4: local avoidance, each returns a force ----------
    FVector Separation();       // push away from nearby agents
    FVector AvoidObstacles();   // feelers: push away from walls and props just ahead

protected:
    virtual void BeginPlay() override;

private:
    enum class EMode : uint8 { None, Seek, Arrive };

    void ApplySteering(const FVector& Steering, float DeltaTime);
    void DrawDebug() const;
    void DrawAvoidanceDebug() const;
    FVector GetPosition() const;

    EMode Mode = EMode::None;
    FVector CommandTarget = FVector::ZeroVector;

    FVector Velocity = FVector::ZeroVector;      // our velocity (2D, Z = 0)
    FVector LastDesired = FVector::ZeroVector;   // for debug drawing
    FVector LastSteering = FVector::ZeroVector;
    FVector DebugTarget = FVector::ZeroVector;
    float WanderAngle = 0.f;                     // degrees, around the wander circle

    // Week 2 Session 4: remembered for debug drawing
    FVector LastSeparation = FVector::ZeroVector;
    FVector LastAvoidance = FVector::ZeroVector;
    TArray<FSteeringFeeler> LastFeelers;
};
