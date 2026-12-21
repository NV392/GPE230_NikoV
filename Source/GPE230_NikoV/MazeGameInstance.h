#pragma once
#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MazeGameInstance.generated.h"

class UMazeSaveGame;
class USoundMix;
class USoundClass;
class UUserWidget;
class USoundBase;

UCLASS()
class GPE230_NIKOV_API UMazeGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    //Runs when the game launches
    virtual void Init() override;
    //Opens the main menu
    UFUNCTION(BlueprintCallable, Category = "Levels")
    void OpenMainMenu();
    //Opens a level if it's unlocked
    UFUNCTION(BlueprintCallable, Category = "Levels")
    void OpenLevelByNumber(int32 LevelNumber);
    //Restarts the level
    UFUNCTION(BlueprintCallable, Category = "Levels")
    void RestartLevel();
    //Opens the next level
    UFUNCTION(BlueprintCallable, Category = "Levels")
    void OpenNextLevel();
    //Quits the game
    UFUNCTION(BlueprintCallable, Category = "Levels")
    void QuitGame();
    //Checks if a level is unlocked
    UFUNCTION(BlueprintPure, Category = "Levels")
    bool IsLevelUnlocked(int32 LevelNumber) const;
    //Saves the level as completed
    void CompleteCurrentLevel();
    //Gets the current level's number
    int32 GetCurrentLevelNumber() const;
    //Shows a menu and pauses the game
    void ShowMenu(TSubclassOf<UUserWidget> MenuClass);
    //Closes a menu and unpauses the game
    UFUNCTION(BlueprintCallable, Category = "Menus")
    void ResumeGame(UUserWidget* Menu);
    //Sets the volume settings
    UFUNCTION(BlueprintCallable, Category = "Audio")
    void SetMasterVolume(float Volume);
    UFUNCTION(BlueprintCallable, Category = "Audio")
    void SetMusicVolume(float Volume);
    UFUNCTION(BlueprintCallable, Category = "Audio")
    void SetSFXVolume(float Volume);
    //Gets the volume settings
    UFUNCTION(BlueprintPure, Category = "Audio")
    float GetMasterVolume() const;
    UFUNCTION(BlueprintPure, Category = "Audio")
    float GetMusicVolume() const;
    UFUNCTION(BlueprintPure, Category = "Audio")
    float GetSFXVolume() const;
    //Applies the saved volume settings
    UFUNCTION(BlueprintCallable, Category = "Audio")
    void ApplyVolume();
    //Main menu music
    UPROPERTY(EditDefaultsOnly, Category = "Audio")
    TObjectPtr<USoundBase> MenuMusic;
    //Button click sound
    UPROPERTY(EditDefaultsOnly, Category = "Audio")
    TObjectPtr<USoundBase> ClickSound;

protected:
    //The main menu level
    UPROPERTY(EditDefaultsOnly, Category = "Levels")
    FName MainMenuLevelName = FName(TEXT("MainMenu"));
    //The level names in order
    UPROPERTY(EditDefaultsOnly, Category = "Levels")
    TArray<FName> LevelNames = { FName(TEXT("Level_01")), FName(TEXT("Level_02")), FName(TEXT("Level_03")) };
    //Used to change volume
    UPROPERTY(EditDefaultsOnly, Category = "Audio")
    TObjectPtr<USoundMix> VolumeMix;
    //Music sound class
    UPROPERTY(EditDefaultsOnly, Category = "Audio")
    TObjectPtr<USoundClass> MusicClass;
    //Sound effects sound class
    UPROPERTY(EditDefaultsOnly, Category = "Audio")
    TObjectPtr<USoundClass> SFXClass;

private:
    //Saves the game
    void SaveProgress();
    //The save data
    UPROPERTY()
    TObjectPtr<UMazeSaveGame> SaveData;
};
