#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Door.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class USoundBase;

UCLASS()
class GPE230_NIKOV_API ADoor : public AActor
{
    GENERATED_BODY()

public:
    //Door constructor
    ADoor();

protected:
    //Activates when the game starts
    virtual void BeginPlay() override;

private:
    //Triggered when the door detects overlapping
    UFUNCTION()
    void OnTriggerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
    //The door's root
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USceneComponent> DoorRoot;
    //The door's mesh visual
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> DoorMesh;
    //Checks if the player has the key
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UBoxComponent> Trigger;
    //The key that opens this door
    UPROPERTY(EditAnywhere, Category = "Door")
    FName KeyID = FName(TEXT("Key1"));
    //How high the door moves when it opens
    UPROPERTY(EditAnywhere, Category = "Door")
    float OpenHeight = 400.f;
    //Door sound
    UPROPERTY(EditDefaultsOnly, Category = "Door")
    TObjectPtr<USoundBase> OpenSound;
    //Whether or not the door is open
    bool bIsOpen = false;
};
