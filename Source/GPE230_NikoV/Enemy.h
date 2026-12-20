#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Enemy.generated.h"

class UAnimSequence;

UCLASS()
class GPE230_NIKOV_API AEnemy : public ACharacter
{
    GENERATED_BODY()

public:
    //Enemy constructor
    AEnemy();
    //Sets up the enemy's ability to be stunned
    void Stun(float Duration);

protected:
    //Runs when the game starts, having the enemy do their idle animation
    virtual void BeginPlay() override;

private:
    //Sets up the enemy's ability to stop being stunned
    void EndStun();
    //Variable that makes it clear whether or not enemy is stunned
    UPROPERTY(VisibleAnywhere, Category = "Stun")
    bool bIsStunned = false;
    //The idle animation
    UPROPERTY(EditAnywhere, Category = "Animation")
    TObjectPtr<UAnimSequence> IdleAnimation;
    //The stunned animation
    UPROPERTY(EditAnywhere, Category = "Animation")
    TObjectPtr<UAnimSequence> StunAnimation;
    //Timer for ending stuns
    FTimerHandle StunTimer;
};
