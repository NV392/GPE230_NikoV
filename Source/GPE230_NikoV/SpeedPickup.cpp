#include "SpeedPickup.h"
#include "HeroCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void ASpeedPickup::ApplyPickup(AHeroCharacter* Hero)
{
    //Makes the character faster
    Hero->GetCharacterMovement()->MaxWalkSpeed += SpeedIncrease;
    //Shows the new speed to make it clear its working
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Yellow, FString::Printf(TEXT("Speed: %f"), Hero->GetCharacterMovement()->MaxWalkSpeed));
    }
}
