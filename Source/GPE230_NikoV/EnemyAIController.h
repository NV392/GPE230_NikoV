#pragma once
#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "EnemyAIController.generated.h"

class UAIPerceptionComponent;
class UAISenseConfig_Sight;

UCLASS()
class GPE230_NIKOV_API AEnemyAIController : public AAIController
{
    GENERATED_BODY()

public:
    //AI controller constructor
    AEnemyAIController();

protected:
    //Activates when the game starts
    virtual void BeginPlay() override;
    //Starts the Behavior Tree
    virtual void OnPossess(APawn* InPawn) override;

private:
    //Triggered when the enemy sees or loses sight of something
    UFUNCTION()
    void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
    //The enemy's senses
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UAIPerceptionComponent> AIPerception;
    //The enemy's sight
    UPROPERTY()
    TObjectPtr<UAISenseConfig_Sight> SightConfig;
};
