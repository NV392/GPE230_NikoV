#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "MazeSaveGame.generated.h"

UCLASS()
class GPE230_NIKOV_API UMazeSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    //The furthest completed level
    UPROPERTY()
    int32 HighestCompletedLevel = 0;
    //Master volume
    UPROPERTY()
    float MasterVolume = 1.f;
    //Music volume
    UPROPERTY()
    float MusicVolume = 1.f;
    //Sound effects volume
    UPROPERTY()
    float SFXVolume = 1.f;
};
