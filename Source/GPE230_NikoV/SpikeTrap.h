#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpikeTrap.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USoundBase;

UCLASS()
class GPE230_NIKOV_API ASpikeTrap : public AActor
{
    GENERATED_BODY()

public:
    //Spike trap constructor
    ASpikeTrap();

protected:
    //Activates when the game starts
    virtual void BeginPlay() override;

private:
    //Triggered when the trap detects overlapping
    UFUNCTION()
    void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
    //Detects overlapping
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UBoxComponent> Box;
    //The mesh visual
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> TrapMesh;
    //Trap damage
    UPROPERTY(EditAnywhere, Category = "Trap")
    float Damage = 15.f;
    //Trap sound
    UPROPERTY(EditDefaultsOnly, Category = "Trap")
    TObjectPtr<USoundBase> TrapSound;
};
