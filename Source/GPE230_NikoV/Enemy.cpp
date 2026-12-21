#include "Enemy.h"
#include "EnemyAIController.h"
#include "HeroCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"
#include "Animation/AnimSequence.h"
#include "Sound/SoundBase.h"

AEnemy::AEnemy()
{
    //Lets Tick run every frame
    PrimaryActorTick.bCanEverTick = true;
    //Makes the enemy use the AI controller
    AIControllerClass = AEnemyAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    //Makes the enemy face their movement direction
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    //Makes the enemy slower than the player
    GetCharacterMovement()->MaxWalkSpeed = 300.f;
}

void AEnemy::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    //Picks the animation based on what the enemy is doing
    UAnimSequence* DesiredAnimation = IdleAnimation;
    if (bIsStunned)
    {
        DesiredAnimation = StunAnimation;
    }
    else if (GetWorld()->GetTimeSeconds() < PunchEndTime)
    {
        DesiredAnimation = PunchAnimation;
    }
    else if (GetVelocity().Size2D() > 10.f)
    {
        DesiredAnimation = RunAnimation;
    }
    //Plays the new animation if it changed
    if (DesiredAnimation && DesiredAnimation != CurrentAnimation)
    {
        GetMesh()->PlayAnimation(DesiredAnimation, DesiredAnimation != PunchAnimation);
        CurrentAnimation = DesiredAnimation;
    }
}

void AEnemy::Stun(float Duration)
{
    //Marks the enemy as stunned
    bIsStunned = true;
    //Stops the enemy from moving
    GetCharacterMovement()->StopMovementImmediately();
    //Tells the Behavior Tree the enemy is stunned
    SetBlackboardStunned(true);
    //Once the stun ends, call EndStun
    GetWorldTimerManager().SetTimer(StunTimer, this, &AEnemy::EndStun, Duration);
}

void AEnemy::EndStun()
{
    //Marks the enemy as not stunned
    bIsStunned = false;
    SetBlackboardStunned(false);
}

void AEnemy::SetBlackboardStunned(bool bStunned)
{
    //Gets the enemy's Blackboard
    if (AAIController* AIController = Cast<AAIController>(GetController()))
    {
        if (UBlackboardComponent* Blackboard = AIController->GetBlackboardComponent())
        {
            Blackboard->SetValueAsBool(FName("IsStunned"), bStunned);
        }
    }
}

void AEnemy::Punch()
{
    //Makes sure stunned enemies can't punch
    if (bIsStunned)
    {
        return;
    }
    //Plays the punch animation
    if (PunchAnimation)
    {
        PunchEndTime = GetWorld()->GetTimeSeconds() + PunchAnimation->GetPlayLength();
    }
    //Plays the punch sound
    if (PunchSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, PunchSound, GetActorLocation());
    }
    //Damages the player if they're in range
    AHeroCharacter* Hero = Cast<AHeroCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (Hero && FVector::Dist(GetActorLocation(), Hero->GetActorLocation()) <= PunchRange)
    {
        UGameplayStatics::ApplyDamage(Hero, PunchDamage, GetController(), this, UDamageType::StaticClass());
    }
}
