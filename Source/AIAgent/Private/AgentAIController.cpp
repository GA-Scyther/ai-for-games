// AgentAIController.cpp
// GAP5505 AI for Games - Week 1 Session 1 solution
#include "AgentAIController.h"
#include "PatrolRouteComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/Engine.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "TimerManager.h"

void AAgentAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn); // always let the engine do its part first
	// The patrol route lives on the BODY, so each placed enemy can have its own.
	Route = InPawn->FindComponentByClass<UPatrolRouteComponent>();
	if (!Route || Route->PatrolPoints.Num() == 0)
	{
		ShowMessage(FString::Printf(TEXT("%s has no patrol points"), *InPawn->GetName()), FColor::
			Red);
		return;
	}
	// Walk, don't run.
	if (ACharacter* MyCharacter = GetCharacter())
	{
		MyCharacter->GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
	}
	// For a pawn placed in the level, OnPossess runs while the level is still loading,
	// before navigation is ready. Start moving half a second later instead.
	GetWorldTimerManager().SetTimer(PatrolTimer, this, &AAgentAIController::MoveToNextPoint, 0.5f,
		false);
}

void AAgentAIController::MoveToNextPoint()
{
	AActor* Target = Route ? Route->PatrolPoints[CurrentIndex].Get() : nullptr;
	if (!Target)
	{
		return;
	}
	DrawDebugSphere(GetWorld(), Target->GetActorLocation(), 40.f, 12, FColor::Yellow, false, 3.f);
	const EPathFollowingRequestResult::Type Result = MoveToLocation(Target->GetActorLocation(),
		AcceptanceRadius);
	if (Result == EPathFollowingRequestResult::Failed)
	{
		ShowMessage(TEXT("Move failed: is the patrol point on the NavMesh (green area)?"), FColor::
			Red);
	}
}

void AAgentAIController::IncrementIndex()
{
	if (Route->bPingPong)
	{
		if (!bReverse && CurrentIndex + 1 >= Route->PatrolPoints.Num())
		{
			bReverse = true;
			CurrentIndex--;
		}
		else if (bReverse && CurrentIndex - 1 < 0)
		{
			bReverse = false;
			CurrentIndex++;
		}
		else if (!bReverse)
		{
			CurrentIndex++;
		}
		else if (bReverse)
		{
			CurrentIndex--;
		}
	}
	else
	{
		// Default
		// Next point; % wraps back to 0 at the end so the route loops.
		CurrentIndex = (CurrentIndex + 1) % Route->PatrolPoints.Num();
	}
}

void AAgentAIController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result
)
{
	Super::OnMoveCompleted(RequestID, Result);
	if (!Route || Route->PatrolPoints.Num() == 0)
	{
		return;
	}
	if (Result.IsSuccess())
	{
		// Next point; % wraps back to 0 at the end so the route loops.
		//CurrentIndex = (CurrentIndex + 1) % Route->PatrolPoints.Num();
		IncrementIndex();

		LookAroundRandomly();
		// A random pause looks less robotic.
		const float Wait = FMath::FRandRange(MinWaitTime, MaxWaitTime);
		GetWorldTimerManager().SetTimer(PatrolTimer, this, &AAgentAIController::MoveToNextPoint,
			Wait, false);
	}
	else
	{
		// Could not get there: try again in a second.
		GetWorldTimerManager().SetTimer(PatrolTimer, this, &AAgentAIController::MoveToNextPoint, 1.f, false);
	}
}

void AAgentAIController::LookAroundRandomly()
{
	
	FVector LookPosition = FVector(FMath::FRandRange(-1.f, 1.f), FMath::FRandRange(-1.f, 1.f), 0) * 256;
	ShowMessage((GetPawn()->GetActorLocation() + LookPosition).ToCompactString(), FColor::
		Red);
	SetFocalPoint(GetPawn()->GetActorLocation() + LookPosition, EAIFocusPriority::Move);
}

void AAgentAIController::ShowMessage(const FString& Text, const FColor& Color) const
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, Color, Text);
	}
	UE_LOG(LogTemp, Warning, TEXT("%s"), *Text);
}
