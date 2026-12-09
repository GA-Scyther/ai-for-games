// PatrolRouteComponent.h
// GAP5505 AI for Games - Week 1 Session 1 solution
// A reusable part you add to any enemy: "this enemy HAS a patrol route".
#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PatrolRouteComponent.generated.h"


// BlueprintSpawnableComponent = appears in the "Add Component" list in Blueprints.
UCLASS(ClassGroup = (AI), meta = (BlueprintSpawnableComponent))
class UPatrolRouteComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// EditInstanceOnly = set on each enemy placed in the level (each can have its own route).
	// Pick Target Point actors from the level, in the order they should be visited.
	UPROPERTY(EditInstanceOnly, Category = "Patrol")
	TArray<TObjectPtr<AActor>> PatrolPoints;

	UPROPERTY(EditInstanceOnly, Category = "Patrol")
	bool bPingPong = true;

};