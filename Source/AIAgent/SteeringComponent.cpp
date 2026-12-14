// SteeringComponent.cpp
// GAP5505 AI for Games - Week 2 Session 3 (STARTER: complete TODO 1-3)

#include "SteeringComponent.h"

#include "DrawDebugHelpers.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

USteeringComponent::USteeringComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void USteeringComponent::BeginPlay()
{
    Super::BeginPlay();

    // Let OUR steering decide how the agent accelerates: the movement component just follows.
    if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        UCharacterMovementComponent* Move = Character->GetCharacterMovement();
        Move->MaxWalkSpeed = MaxSpeed;
        Move->MaxAcceleration = 10000.f;
        Move->BrakingDecelerationWalking = 10000.f;
        Move->bOrientRotationToMovement = true;   // face the way we move
    }
    WanderAngle = FMath::FRandRange(0.f, 360.f);
}

FVector USteeringComponent::GetPosition() const
{
    return GetOwner()->GetActorLocation();
}

// ============================================================================
// Commands from the AI controller
// ============================================================================

void USteeringComponent::SeekTo(const FVector& Target)   { Mode = EMode::Seek;   CommandTarget = Target; }
void USteeringComponent::ArriveAt(const FVector& Target) { Mode = EMode::Arrive; CommandTarget = Target; }
void USteeringComponent::StopMoving()                    { Mode = EMode::None; }

bool USteeringComponent::HasArrived() const
{
    FVector ToTarget = CommandTarget - GetPosition();
    ToTarget.Z = 0.f;
    return Mode == EMode::Arrive && ToTarget.Size() < ArriveTolerance * 2.f && Velocity.Size() < 30.f;
}

// ============================================================================
// The behaviours
// ============================================================================

// SEEK: full speed straight at the target
FVector USteeringComponent::Seek(const FVector& Target)
{
    FVector ToTarget = Target - GetPosition();
    ToTarget.Z = 0.f;

    const FVector Desired = ToTarget.GetSafeNormal() * MaxSpeed;   // the velocity we WANT
    LastDesired = Desired;
    DebugTarget = Target;
    return Desired - Velocity;                                     // steering = desired - current
}

// FLEE: full speed straight away from the threat (only when it is close)
FVector USteeringComponent::Flee(const FVector& Threat)
{
    DebugTarget = Threat;

    // TODO 1 (Flee):
    //  a) AwayFromThreat = our position - Threat  (set Z to 0)
    //  b) if AwayFromThreat is longer than PanicDistance: set LastDesired to zero and return -Velocity (slow down)
    //  c) Desired = AwayFromThreat, normalised, times MaxSpeed. Store it in LastDesired.
    //  d) return Desired - Velocity
    // Hint: it is Seek with the direction reversed.


    // a
    FVector AwayFromThreat = GetPosition() - Threat;
    AwayFromThreat.Z = 0.f;
    // b
    if (AwayFromThreat.Length() > PanicDistance)
    {
        LastDesired = FVector::ZeroVector;
        return -Velocity;
    }

    // c
    const FVector Desired = AwayFromThreat.GetSafeNormal() * MaxSpeed;   // the velocity we WANT
    LastDesired = Desired;
    // d
    return Desired - Velocity;
}

// ARRIVE: like seek, but slow down inside the slowing radius and stop on the target
FVector USteeringComponent::Arrive(const FVector& Target)
{
    DebugTarget = Target;

    // TODO 2 (Arrive):
    //  a) ToTarget = Target - our position (Z = 0), and Distance = its length
    //  b) if Distance < ArriveTolerance: LastDesired = zero, return -Velocity (brake)
    //  c) Speed = MaxSpeed * min(Distance / SlowingRadius, 1)
    //  d) Desired = direction to target * Speed   (direction = ToTarget / Distance). Store in LastDesired.
    //  e) return Desired - Velocity

    // a
    FVector ToTarget = Target - GetPosition();
    ToTarget.Z = 0.f;

    // b
    if (ToTarget.Length() < ArriveTolerance)
    {
        LastDesired = FVector::ZeroVector;
        return -Velocity;
    }

    float Speed = MaxSpeed * FMath::Min(ToTarget.Length() / SlowingRadius, 1);
    const FVector Desired = ToTarget.GetSafeNormal() * Speed;   // the velocity we WANT
    LastDesired = Desired;

    return Desired - Velocity;

}

// WANDER: seek a point on a circle in front of us that drifts a little each frame
FVector USteeringComponent::Wander(float DeltaTime)
{
    WanderAngle += FMath::FRandRange(-1.f, 1.f) * WanderJitter * DeltaTime;

    const FVector Forward = Velocity.IsNearlyZero() ? GetOwner()->GetActorForwardVector() : Velocity.GetSafeNormal();
    const FVector CircleCentre = GetPosition() + Forward * WanderDistance;
    const float Radians = FMath::DegreesToRadians(WanderAngle);
    const FVector WanderTarget = CircleCentre + FVector(FMath::Cos(Radians), FMath::Sin(Radians), 0.f) * WanderRadius;

    if (bDrawDebug)
    {
        DrawDebugCircle(GetWorld(), CircleCentre, WanderRadius, 24, FColor::Purple, false, -1.f, 0, 1.5f,
            FVector(1, 0, 0), FVector(0, 1, 0), false);
    }
    return Seek(WanderTarget);
}

// PURSUE: seek where the quarry WILL be, not where it is
FVector USteeringComponent::Pursue(const AActor* Quarry)
{
    if (!Quarry)
    {
        return FVector::ZeroVector;
    }

    // TODO 3 (Pursue):
    //  a) Distance = 2D distance from us to the quarry   (FVector::Dist2D)
    //  b) PredictionTime = Distance / MaxSpeed, but no more than MaxPredictionTime
    //  c) FuturePosition = quarry location + quarry velocity * PredictionTime   (Quarry->GetVelocity())
    //  d) return Seek(FuturePosition)


    // a
    float Distance = FVector::Dist2D(GetPosition(), Quarry->GetActorLocation());
    // b
    float PredictionTime = FMath::Min(Distance / MaxSpeed, MaxPredictionTime);
    // c
    FVector FurturePosition = Quarry->GetActorLocation() + Quarry->GetVelocity() * PredictionTime;
    // d
    return Seek(FurturePosition);
}

// ============================================================================
// Every frame: choose a behaviour, apply the force, move
// ============================================================================

void USteeringComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    // Start from how we are REALLY moving (walls and slopes may have changed it)
    Velocity = GetOwner()->GetVelocity();
    Velocity.Z = 0.f;

    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    FVector Steering = FVector::ZeroVector;
    bool bActive = true;

    switch (TestBehaviour)
    {
    case ESteeringTest::SeekPlayer:     Steering = Player ? Seek(Player->GetActorLocation()) : FVector::ZeroVector; break;
    case ESteeringTest::FleePlayer:     Steering = Player ? Flee(Player->GetActorLocation()) : FVector::ZeroVector; break;
    case ESteeringTest::ArriveAtPlayer: Steering = Player ? Arrive(Player->GetActorLocation()) : FVector::ZeroVector; break;
    case ESteeringTest::PursuePlayer:   Steering = Pursue(Player); break;
    case ESteeringTest::Wander:         Steering = Wander(DeltaTime); break;
    case ESteeringTest::None:
        // No test running: do what the AI controller asked
        if (Mode == EMode::Seek)        { Steering = Seek(CommandTarget); }
        else if (Mode == EMode::Arrive) { Steering = Arrive(CommandTarget); }
        else                            { bActive = false; }
        break;
    }

    if (bActive)
    {
        // Mix in local avoidance with a weighted sum. ApplySteering limits the total to MaxForce.
        LastAvoidance = bUseObstacleAvoidance ? AvoidObstacles() : FVector::ZeroVector;
        LastSeparation = bUseSeparation ? Separation() : FVector::ZeroVector;
        Steering += LastAvoidance * AvoidanceWeight + LastSeparation * SeparationWeight;

        ApplySteering(Steering, DeltaTime);
    }
    else
    {
        LastDesired = LastSteering = FVector::ZeroVector;
        LastAvoidance = LastSeparation = FVector::ZeroVector;
        LastFeelers.Reset();
    }

    if (bDrawDebug)
    {
        DrawDebug();
        DrawAvoidanceDebug();
    }
}

void USteeringComponent::ApplySteering(const FVector& Steering, float DeltaTime)
{
    // 1. Limit the force: this is what makes turning and speeding up smooth
    FVector Force = Steering;
    Force.Z = 0.f;
    Force = Force.GetClampedToMaxSize(MaxForce);
    LastSteering = Force;

    // 2. Change the velocity a little (acceleration x time), never faster than MaxSpeed
    Velocity += Force * DeltaTime;
    Velocity = Velocity.GetClampedToMaxSize(MaxSpeed);

    // 3. Tell the character to move at that velocity. The scale (0..1) sets the speed.
    if (APawn* Pawn = Cast<APawn>(GetOwner()))
    {
        Pawn->AddMovementInput(Velocity.GetSafeNormal(), Velocity.Size() / MaxSpeed);
    }
}

void USteeringComponent::DrawDebug() const
{
    UWorld* World = GetWorld();
    const FVector Pos = GetPosition();
    const FVector Up(0.f, 0.f, 60.f);
    const float Scale = 0.5f;   // draw vectors at half length so they fit on screen

    DrawDebugLine(World, Pos + Up, Pos + Up + Velocity * Scale, FColor::Green, false, -1.f, 0, 4.f);           // current velocity
    DrawDebugLine(World, Pos + Up, Pos + Up + LastDesired * Scale, FColor::Blue, false, -1.f, 0, 2.f);         // desired velocity
    DrawDebugLine(World, Pos + Up + Velocity * Scale, Pos + Up + Velocity * Scale + LastSteering * Scale,
        FColor::Red, false, -1.f, 0, 3.f);                                                                      // steering force

    const bool bArriving = Mode == EMode::Arrive || TestBehaviour == ESteeringTest::ArriveAtPlayer;
    if (bArriving)
    {
        DrawDebugCircle(World, DebugTarget, SlowingRadius, 32, FColor::Orange, false, -1.f, 0, 2.f,
            FVector(1, 0, 0), FVector(0, 1, 0), false);
    }
    if (TestBehaviour == ESteeringTest::FleePlayer)
    {
        DrawDebugCircle(World, DebugTarget, PanicDistance, 48, FColor::Red, false, -1.f, 0, 1.f,
            FVector(1, 0, 0), FVector(0, 1, 0), false);
    }
}
