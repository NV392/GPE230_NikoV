#include "HealthPickup.h"
#include "HeroCharacter.h"

AHealthPickup::AHealthPickup()
{
    //Makes this pickup green
    PickupColor = FLinearColor::Green;
}

void AHealthPickup::ApplyPickup(AHeroCharacter* Hero)
{
    //Heal that doesn't set you above your maximum health
    Hero->Heal(HealAmount);
}
