#pragma once
#include "CoreMinimal.h"
#include "Pickup.h"
#include "SpeedPickup.generated.h"

UCLASS()
class GPE230_NIKOV_API ASpeedPickup : public APickup
{
    GENERATED_BODY()

public:
    //Pickup constructor
    ASpeedPickup();

protected:
    //Override for this pickup so that it can speed up the player
    virtual void ApplyPickup(AHeroCharacter* Hero) override;

private:
    //The amount of speed this pickup adds
    UPROPERTY(EditAnywhere, Category = "Pickup")
    float SpeedIncrease = 300.f;
};
