#pragma once
#include "CoreMinimal.h"
#include "Pickup.h"
#include "HealthPickup.generated.h"

UCLASS()
class GPE230_NIKOV_API AHealthPickup : public APickup
{
    GENERATED_BODY()

public:
    //Pickup constructor
    AHealthPickup();

protected:
    //Override for this pickup so that it can heal
    virtual void ApplyPickup(AHeroCharacter* Hero) override;

private:
    //The amount of health this pickup restores
    UPROPERTY(EditAnywhere, Category = "Pickup")
    float HealAmount = 25.f;
};
