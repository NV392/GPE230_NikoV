#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MenuGameMode.generated.h"

UCLASS()
class GPE230_NIKOV_API AMenuGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    //Menu game mode constructor
    AMenuGameMode();

protected:
    //Activates when the game starts
    virtual void BeginPlay() override;
};
