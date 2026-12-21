#include "EnemyAIController.h"
#include "Enemy.h"
#include "HeroCharacter.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"

AEnemyAIController::AEnemyAIController()
{
    //Sets up the enemy's sight
    AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
    SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
    //Sight range and view angle
    SightConfig->SightRadius = 1500.f;
    SightConfig->LoseSightRadius = 2000.f;
    SightConfig->PeripheralVisionAngleDegrees = 60.f;
    //Makes sure the enemy can see the player
    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
    //Gives the enemy sight
    AIPerception->ConfigureSense(*SightConfig);
    AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());
    SetPerceptionComponent(*AIPerception);
}

void AEnemyAIController::BeginPlay()
{
    Super::BeginPlay();
    //Detects when the enemy sees something
    AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyAIController::OnTargetPerceptionUpdated);
}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    //Makes sure the pawn is an enemy
    AEnemy* Enemy = Cast<AEnemy>(InPawn);
    if (!Enemy)
    {
        UE_LOG(LogTemp, Warning, TEXT("EnemyAI: %s is not an Enemy, so no Behavior Tree was started"), *GetNameSafe(InPawn));
        return;
    }
    //Makes sure the enemy has a Behavior Tree
    if (!Enemy->BehaviorTree)
    {
        UE_LOG(LogTemp, Warning, TEXT("EnemyAI: %s has no Behavior Tree set in its Class Defaults"), *Enemy->GetName());
        return;
    }
    //Starts the Behavior Tree
    if (!RunBehaviorTree(Enemy->BehaviorTree) || !GetBlackboardComponent())
    {
        UE_LOG(LogTemp, Warning, TEXT("EnemyAI: %s could not start %s (check its Blackboard Asset)"), *Enemy->GetName(), *Enemy->BehaviorTree->GetName());
        return;
    }
    //Gives the Blackboard its starting values
    GetBlackboardComponent()->SetValueAsVector(FName("HomeLocation"), Enemy->GetActorLocation());
    GetBlackboardComponent()->SetValueAsBool(FName("IsGuard"), Enemy->bIsGuard);
    UE_LOG(LogTemp, Display, TEXT("EnemyAI: %s started %s"), *Enemy->GetName(), *Enemy->BehaviorTree->GetName());
}

void AEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
    //Makes sure only the player is tracked
    if (!Cast<AHeroCharacter>(Actor) || !GetBlackboardComponent())
    {
        return;
    }
    //Tracks the player when seen and stops when lost
    if (Stimulus.WasSuccessfullySensed())
    {
        GetBlackboardComponent()->SetValueAsObject(FName("TargetActor"), Actor);
    }
    else
    {
        GetBlackboardComponent()->ClearValue(FName("TargetActor"));
    }
}
