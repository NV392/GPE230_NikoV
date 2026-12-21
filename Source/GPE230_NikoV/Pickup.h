#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Pickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class USoundBase;
class AHeroCharacter;

UCLASS(Abstract)
class GPE230_NIKOV_API APickup : public AActor
{
    GENERATED_BODY()

public:
    //Pickup constructor
    APickup();

protected:
    //Activates when the game starts
    virtual void BeginPlay() override;
    //Sets up the pickup's ability to be picked up
    virtual void ApplyPickup(AHeroCharacter* Hero) PURE_VIRTUAL(APickup::ApplyPickup, );
    //The pickup's color
    UPROPERTY(EditDefaultsOnly, Category = "Pickup")
    FLinearColor PickupColor = FLinearColor::White;
    //Pickup sound
    UPROPERTY(EditDefaultsOnly, Category = "Pickup")
    TObjectPtr<USoundBase> PickupSound;

private:
    //Triggered when the pickup detects overlapping
    UFUNCTION()
    void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
    //Detects overlapping
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USphereComponent> Sphere;
    //The mesh visual
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> PickupMesh;
};
