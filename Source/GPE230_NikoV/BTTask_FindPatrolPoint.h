#pragma once
#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_FindPatrolPoint.generated.h"

UCLASS()
class GPE230_NIKOV_API UBTTask_FindPatrolPoint : public UBTTask_BlackboardBase
{
    GENERATED_BODY()

public:
    //Find patrol point constructor
    UBTTask_FindPatrolPoint();
    //Runs when the behavior tree reaches this task
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
    //Patrol range
    UPROPERTY(EditAnywhere, Category = "Patrol")
    float PatrolRadius = 1000.f;
};
