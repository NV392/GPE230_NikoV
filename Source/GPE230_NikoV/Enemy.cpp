#include "Enemy.h"
#include "Animation/AnimSequence.h"

AEnemy::AEnemy()
{
    //Disables tick since it isn't needed
    PrimaryActorTick.bCanEverTick = false;
}

void AEnemy::BeginPlay()
{
    Super::BeginPlay();
    //Loops the idle animation
    if (IdleAnimation)
    {
        GetMesh()->PlayAnimation(IdleAnimation, true);
    }
}

void AEnemy::Stun(float Duration)
{
    //Marks the enemy as stunned
    bIsStunned = true;
    //Plays a looping stunned animation
    if (StunAnimation)
    {
        GetMesh()->PlayAnimation(StunAnimation, true);
    }
    //Once the stun ends, call EndStun
    GetWorldTimerManager().SetTimer(StunTimer, this, &AEnemy::EndStun, Duration);
}

void AEnemy::EndStun()
{
    //Marks the enemy as not stunned
    bIsStunned = false;
    //Returns the enemy to their idle animation
    if (IdleAnimation)
    {
        GetMesh()->PlayAnimation(IdleAnimation, true);
    }
}
