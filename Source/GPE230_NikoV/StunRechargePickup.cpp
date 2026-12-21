#include "StunRechargePickup.h"
#include "HeroCharacter.h"

AStunRechargePickup::AStunRechargePickup()
{
    //Makes this pickup blue
    PickupColor = FLinearColor(0.2f, 0.5f, 1.f);
}

void AStunRechargePickup::ApplyPickup(AHeroCharacter* Hero)
{
    //Makes the stun usable again
    Hero->ResetStunCooldown();
}
