#pragma once
#include "CoreMinimal.h"
#include "Pickup.h"
#include "SpeedPickup.generated.h"

UCLASS()
class GPE230_NIKOV_API ASpeedPickup : public APickup
{
    GENERATED_BODY()

protected:
    //Override for this pickup so that it can speed you up
    virtual void ApplyPickup(AHeroCharacter* Hero) override;

private:
    //How much faster this pickup makes you
    UPROPERTY(EditAnywhere, Category = "Pickup")
    float SpeedIncrease = 300.f;
};

