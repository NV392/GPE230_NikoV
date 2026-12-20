#include "HeroAnimInstance.h"
#include "HeroCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UHeroAnimInstance::NativeInitializeAnimation()
{
    Super::NativeInitializeAnimation();
    //Gets character from pawn
    HeroCharacter = Cast<AHeroCharacter>(TryGetPawnOwner());
    //Stores character's movement component
    if (HeroCharacter)
    {
        HeroMovement = HeroCharacter->GetCharacterMovement();
    }
}

void UHeroAnimInstance::NativeUpdateAnimation(float DeltaTime)
{
    Super::NativeUpdateAnimation(DeltaTime);
    //If the movement component exists...
    if (HeroMovement)
    {
        //Get its speed
        GroundSpeed = HeroMovement->Velocity.Size2D();
        //And ask if its character is airborne
        bIsFalling = HeroMovement->IsFalling();
    }
}
