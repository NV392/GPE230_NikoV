#pragma once
#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_Punch.generated.h"

UCLASS()
class GPE230_NIKOV_API UBTTask_Punch : public UBTTaskNode
{
    GENERATED_BODY()

public:
    //Punch task constructor
    UBTTask_Punch();
    //Runs when the behavior tree reaches this task
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
