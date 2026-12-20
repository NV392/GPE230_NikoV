#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

UCLASS()
class GPE230_NIKOV_API AItem : public AActor
{
    GENERATED_BODY()

public:
    //Item constructor
    AItem();
    //Runs code every frame
    virtual void Tick(float DeltaTime) override;

protected:
    //Gets called the moment an item exists
    virtual void BeginPlay() override;

private:
    //Assigns the length of debug visuals to a variable
    UPROPERTY(EditAnywhere, Category = "Debug")
    float DebugLineLength = 100.f;
    //Calls the code that draws debug shapes
    void DrawDebugShapes();
};
