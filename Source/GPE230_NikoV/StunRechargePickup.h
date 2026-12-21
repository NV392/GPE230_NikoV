#pragma once
#include "CoreMinimal.h"
#include "Pickup.h"
#include "StunRechargePickup.generated.h"

UCLASS()
class GPE230_NIKOV_API AStunRechargePickup : public APickup
{
    GENERATED_BODY()

public:
    //Pickup constructor
    AStunRechargePickup();

protected:
    //Override for this pickup so that it can reset the stun
    virtual void ApplyPickup(AHeroCharacter* Hero) override;
};
