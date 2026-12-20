#include "Item.h"
#include "DrawDebugHelpers.h"

AItem::AItem()
{
    //Lets Tick run every frame
    PrimaryActorTick.bCanEverTick = true;
}

void AItem::BeginPlay()
{
    Super::BeginPlay();
    //Stores the actor's name for use in the debug message
    const FString ItemName = GetName();
    //Gets the current time since starting
    const float StartTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
    //Sends a warning using stored information from variables
    UE_LOG(LogTemp, Warning, TEXT("Item %s began play at %f seconds"), *ItemName, StartTime);
    //Draws all debug shapes
    DrawDebugShapes();
}

void AItem::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    //Ensures the engine is valid
    if (GEngine)
    {
        //Puts together a message to show onscreen
        const FString Message = FString::Printf(TEXT("Item Name: %s | DeltaTime: %f"), *GetName(), DeltaTime);
        //Creates a debug message that continuously updates
        GEngine->AddOnScreenDebugMessage(1, 60.f, FColor::Cyan, Message);
    }
}

void AItem::DrawDebugShapes()
{
    //Current position of the item
    const FVector startPosition = GetActorLocation();
    //Target position in front of the item that debug visuals will follow
    const FVector endPosition = startPosition + GetActorForwardVector() * DebugLineLength;
    //Draws a debug sphere
    DrawDebugSphere(GetWorld(), startPosition, 25.f, 12, FColor::Red, true);
    //Draws a debug line
    DrawDebugLine(GetWorld(), startPosition, endPosition, FColor::Red, true, -1.f, 0, 1.f);
    //Draws a debug point
    DrawDebugPoint(GetWorld(), endPosition, 15.f, FColor::Red, true);
}
