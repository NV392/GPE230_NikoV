#include "BTTask_FindPatrolPoint.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_FindPatrolPoint::UBTTask_FindPatrolPoint()
{
    //Names the task
    NodeName = TEXT("Find Patrol Point");
    //Only lets vector keys be picked
    BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_FindPatrolPoint, BlackboardKey));
}

EBTNodeResult::Type UBTTask_FindPatrolPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    //Gets the enemy's blackboard
    UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
    if (!Blackboard)
    {
        return EBTNodeResult::Failed;
    }
    //Picks a random point near where the enemy started
    const FVector HomeLocation = Blackboard->GetValueAsVector(FName("HomeLocation"));
    const FVector2D RandomOffset = FMath::RandPointInCircle(PatrolRadius);
    const FVector PatrolPoint = HomeLocation + FVector(RandomOffset.X, RandomOffset.Y, 0.f);
    //Saves the point for move to
    Blackboard->SetValueAsVector(BlackboardKey.SelectedKeyName, PatrolPoint);
    return EBTNodeResult::Succeeded;
}
