#include "BTTask_Punch.h"
#include "Enemy.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

UBTTask_Punch::UBTTask_Punch()
{
    //Names the task
    NodeName = TEXT("Punch");
}

EBTNodeResult::Type UBTTask_Punch::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    //Makes the enemy punch
    if (AAIController* AIController = OwnerComp.GetAIOwner())
    {
        if (AEnemy* Enemy = Cast<AEnemy>(AIController->GetPawn()))
        {
            Enemy->Punch();
            return EBTNodeResult::Succeeded;
        }
    }
    return EBTNodeResult::Failed;
}
