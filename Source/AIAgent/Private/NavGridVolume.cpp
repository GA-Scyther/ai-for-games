// Fill out your copyright notice in the Description page of Project Settings.


#include "NavGridVolume.h"
#include "DrawDebugHelpers.h"

void ANavGridVolume::GenerateNavGrid()
{

    // How many tiles are needed for X and Y axis (Using just one size for now)
    SizeX = TotalSize / GridSize;
    SizeY = SizeX;
    FVector StartPosition = GetActorLocation();

    // Half Size of total
    StartPosition.X -= TotalSize / 2.f - GridSize / 2.f;
    StartPosition.Y -= TotalSize / 2.f - GridSize / 2.f;
    //StartPosition.Z += NavHeight / 2.f;

    // Set size of array
    NavGrid.SetNum(SizeY * SizeX, EAllowShrinking::No);

    // Create collision shape as half size as it uses BoxHalfExtent
    FCollisionShape GridCheckShape = FCollisionShape::MakeBox(FVector(GridSize/2  + SkinSize, GridSize/2 + SkinSize, NavHeight/2 + SkinSize));

    // Iterate through all tile positions, y then x to iterate through contiguous data (maybe)
    for (int Y = 0; Y < SizeY; Y++)
    {
        for (int X = 0; X < SizeX; X++)
        {
            // Start by running line trace downwards
            // Line Trace Not Needed for this, just check on one height
            /*FHitResult Hit;

            //FVector Offset = FVector(X, Y, 0);
            FVector TraceStart = StartPosition + FVector(X, Y, 0);
            FVector TraceEnd = TraceStart + FVector(0, 0, -TotalHeight);

            GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_WorldStatic);*/

            bool bIsColliding = GetWorld()->OverlapAnyTestByChannel(
                StartPosition + FVector(X * GridSize, Y * GridSize, NavHeight / 2),
                FQuat::Identity, // Hopefully an 0 rotation
                CollisionChannel,
                GridCheckShape
            );

            //NavGrid[Y * SizeX + X] = !bIsColliding;
            if (bIsColliding)
            {
                NavGrid[Y * SizeX + X] = false;
            }
            else
            {
                NavGrid[Y * SizeX + X] = true;
            }
        }
    }
}


void ANavGridVolume::DrawDebug()
{
    // Check it is not empty
    if (!NavGrid.IsValidIndex(0) || !NavGrid.IsValidIndex((SizeX*SizeY) - 1)) return;

    FVector StartPosition = GetActorLocation();

    // Half Size of total
    StartPosition.X -= TotalSize / 2.f - GridSize / 2.f;
    StartPosition.Y -= TotalSize / 2.f - GridSize / 2.f;
    //StartPosition.Z += NavHeight / 2.f;

    // Iterate through all tile positions, y then x to iterate through contiguous data (maybe)
    for (int Y = 0; Y < SizeY; Y++)
    {
        for (int X = 0; X < SizeX; X++)
        {
            // If Walkable (true)
            if (NavGrid[Y * SizeX + X])
            {
                DrawDebugBox(GetWorld(), StartPosition + FVector(X * GridSize, Y * GridSize, 0), FVector(GridSize / 2, GridSize / 2, 2), FColor::Green, false, 5.f);

            }
            else
            {
                DrawDebugBox(GetWorld(), StartPosition + FVector(X * GridSize, Y * GridSize, 0), FVector(GridSize / 2, GridSize / 2, 1), FColor::Red, false, 5.f);
            }
        }
    }
}


bool ANavGridVolume::GetTile(int X, int Y)
{
    return NavGrid[Y * SizeX + X];
}

int ANavGridVolume::GlobalToIndex(FVector Position)
{
    FVector StartPosition = GetActorLocation();

    // Half Size of total
    StartPosition.X -= TotalSize / 2.f - GridSize / 2.f;
    StartPosition.Y -= TotalSize / 2.f - GridSize / 2.f;

    StartPosition -= Position;


    return StartPosition.Y * SizeX + StartPosition.X;
}

FVector ANavGridVolume::IndexToGlobal(int index)
{
    FVector Position = GetActorLocation();

    // Half Size of total
    Position.X -= TotalSize / 2.f - GridSize / 2.f;
    Position.Y -= TotalSize / 2.f - GridSize / 2.f;

    Position.X += (int)(index % SizeX);
    Position.Y += (int)(index / SizeX);


    return Position;
}