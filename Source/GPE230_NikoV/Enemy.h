#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Enemy.generated.h"

class UBehaviorTree;
class UAnimSequence;
class USoundBase;

UCLASS()
class GPE230_NIKOV_API AEnemy : public ACharacter
{
    GENERATED_BODY()

public:
    //Enemy constructor
    AEnemy();
    //Runs code every frame
    virtual void Tick(float DeltaTime) override;
    //Sets up the enemy's ability to be stunned
    void Stun(float Duration);
    //Sets up the enemy's ability to punch
    void Punch();
    //Variable that makes it clear whether or not enemy is stunned
    UPROPERTY(BlueprintReadOnly, Category = "Stun")
    bool bIsStunned = false;
    //Whether or not the enemy guards instead of patrolling
    UPROPERTY(EditAnywhere, Category = "AI")
    bool bIsGuard = false;
    //The enemy's Behavior Tree
    UPROPERTY(EditDefaultsOnly, Category = "AI")
    TObjectPtr<UBehaviorTree> BehaviorTree;

private:
    //Sets up the enemy's ability to stop being stunned
    void EndStun();
    //Tells the Behavior Tree if the enemy is stunned
    void SetBlackboardStunned(bool bStunned);
    //The enemy's animations
    UPROPERTY(EditDefaultsOnly, Category = "Animation")
    TObjectPtr<UAnimSequence> IdleAnimation;
    UPROPERTY(EditDefaultsOnly, Category = "Animation")
    TObjectPtr<UAnimSequence> RunAnimation;
    UPROPERTY(EditDefaultsOnly, Category = "Animation")
    TObjectPtr<UAnimSequence> StunAnimation;
    UPROPERTY(EditDefaultsOnly, Category = "Animation")
    TObjectPtr<UAnimSequence> PunchAnimation;
    //Punch sound
    UPROPERTY(EditDefaultsOnly, Category = "Combat")
    TObjectPtr<USoundBase> PunchSound;
    //Punch damage
    UPROPERTY(EditDefaultsOnly, Category = "Combat")
    float PunchDamage = 20.f;
    //Punch range
    UPROPERTY(EditDefaultsOnly, Category = "Combat")
    float PunchRange = 200.f;
    //The animation currently playing
    UPROPERTY()
    TObjectPtr<UAnimSequence> CurrentAnimation;
    //When the punch animation ends
    float PunchEndTime = 0.f;
    //Timer for ending stuns
    FTimerHandle StunTimer;
};
