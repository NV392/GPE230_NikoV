#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EndZone.generated.h"

class UBoxComponent;

UCLASS()
class GPE230_NIKOV_API AEndZone : public AActor
{
    GENERATED_BODY()

public:
    //End zone constructor
    AEndZone();

protected:
    //Activates when the game starts
    virtual void BeginPlay() override;

private:
    //Triggered when the player reaches the exit
    UFUNCTION()
    void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
    //Detects the player reaching the exit
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UBoxComponent> Box;
};
