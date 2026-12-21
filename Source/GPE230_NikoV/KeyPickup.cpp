#include "KeyPickup.h"
#include "HeroCharacter.h"

AKeyPickup::AKeyPickup()
{
    //Makes this pickup orange
    PickupColor = FLinearColor(1.f, 0.6f, 0.f);
}

void AKeyPickup::ApplyPickup(AHeroCharacter* Hero)
{
    //Gives the hero the key
    Hero->AddKey(KeyID);
}
