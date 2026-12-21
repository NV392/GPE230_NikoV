#include "SpeedPickup.h"
#include "HeroCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

ASpeedPickup::ASpeedPickup()
{
    //Makes this pickup yellow
    PickupColor = FLinearColor::Yellow;
}

void ASpeedPickup::ApplyPickup(AHeroCharacter* Hero)
{
    //Makes the character faster
    Hero->GetCharacterMovement()->MaxWalkSpeed += SpeedIncrease;
}
