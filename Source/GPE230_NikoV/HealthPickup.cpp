#include "HealthPickup.h"
#include "HeroCharacter.h"

void AHealthPickup::ApplyPickup(AHeroCharacter* Hero)
{
    //Heal that doesn't set you above your maximum health
    Hero->Heal(HealAmount);
}
