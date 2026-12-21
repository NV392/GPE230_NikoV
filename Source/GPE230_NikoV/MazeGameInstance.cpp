#include "MazeGameInstance.h"
#include "MazeSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Blueprint/UserWidget.h"
#include "Sound/SoundMix.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundBase.h"

//The save file's name
static const FString SaveSlotName = TEXT("MazeSave");

void UMazeGameInstance::Init()
{
    Super::Init();
    //Loads the save file
    if (UGameplayStatics::DoesSaveGameExist(SaveSlotName, 0))
    {
        SaveData = Cast<UMazeSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, 0));
    }
    //Makes new save data if there isn't any
    if (!SaveData)
    {
        SaveData = Cast<UMazeSaveGame>(UGameplayStatics::CreateSaveGameObject(UMazeSaveGame::StaticClass()));
    }
}

void UMazeGameInstance::SaveProgress()
{
    //Saves the game
    if (SaveData)
    {
        UGameplayStatics::SaveGameToSlot(SaveData, SaveSlotName, 0);
    }
}

void UMazeGameInstance::OpenMainMenu()
{
    //Opens the main menu level
    UGameplayStatics::OpenLevel(this, MainMenuLevelName);
}

void UMazeGameInstance::OpenLevelByNumber(int32 LevelNumber)
{
    //Opens the level if it's unlocked
    if (LevelNames.IsValidIndex(LevelNumber - 1) && IsLevelUnlocked(LevelNumber))
    {
        UGameplayStatics::OpenLevel(this, LevelNames[LevelNumber - 1]);
    }
}

void UMazeGameInstance::RestartLevel()
{
    //Reopens the current level
    UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
}

void UMazeGameInstance::OpenNextLevel()
{
    //Gets the next level's number
    const int32 NextLevelNumber = GetCurrentLevelNumber() + 1;
    //Opens the next level, or the main menu after the last level
    if (LevelNames.IsValidIndex(NextLevelNumber - 1))
    {
        UGameplayStatics::OpenLevel(this, LevelNames[NextLevelNumber - 1]);
    }
    else
    {
        OpenMainMenu();
    }
}

void UMazeGameInstance::QuitGame()
{
    //Quits the game
    UKismetSystemLibrary::QuitGame(this, UGameplayStatics::GetPlayerController(this, 0), EQuitPreference::Quit, false);
}

bool UMazeGameInstance::IsLevelUnlocked(int32 LevelNumber) const
{
    //Unlocks each level after the last one is finished
    const int32 HighestCompleted = SaveData ? SaveData->HighestCompletedLevel : 0;
    return LevelNumber <= HighestCompleted + 1;
}

int32 UMazeGameInstance::GetCurrentLevelNumber() const
{
    //Gets the current level's number
    const FName CurrentLevel = FName(*UGameplayStatics::GetCurrentLevelName(this));
    return LevelNames.IndexOfByKey(CurrentLevel) + 1;
}

void UMazeGameInstance::CompleteCurrentLevel()
{
    //Saves only if this is the furthest level
    const int32 CurrentLevelNumber = GetCurrentLevelNumber();
    if (SaveData && CurrentLevelNumber > SaveData->HighestCompletedLevel)
    {
        SaveData->HighestCompletedLevel = CurrentLevelNumber;
        SaveProgress();
    }
}

void UMazeGameInstance::ShowMenu(TSubclassOf<UUserWidget> MenuClass)
{
    //Gets the player controller
    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
    if (!PlayerController || !MenuClass)
    {
        return;
    }
    //Puts the menu on screen
    UUserWidget* Menu = CreateWidget<UUserWidget>(PlayerController, MenuClass);
    Menu->AddToViewport();
    //Pauses the game
    UGameplayStatics::SetGamePaused(this, true);
    //Gives control to the menu and shows the cursor
    PlayerController->SetInputMode(FInputModeUIOnly());
    PlayerController->bShowMouseCursor = true;
}

void UMazeGameInstance::ResumeGame(UUserWidget* Menu)
{
    //Closes the menu
    if (Menu)
    {
        Menu->RemoveFromParent();
    }
    //Unpauses the game
    UGameplayStatics::SetGamePaused(this, false);
    //Gives control back to the game and hides the cursor
    if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0))
    {
        PlayerController->SetInputMode(FInputModeGameOnly());
        PlayerController->bShowMouseCursor = false;
    }
}

void UMazeGameInstance::SetMasterVolume(float Volume)
{
    //Makes sure save data exists
    if (!SaveData)
    {
        return;
    }
    //Saves and applies the new volume
    SaveData->MasterVolume = Volume;
    SaveProgress();
    ApplyVolume();
}

void UMazeGameInstance::SetMusicVolume(float Volume)
{
    //Makes sure save data exists
    if (!SaveData)
    {
        return;
    }
    //Saves and applies the new volume
    SaveData->MusicVolume = Volume;
    SaveProgress();
    ApplyVolume();
}

void UMazeGameInstance::SetSFXVolume(float Volume)
{
    //Makes sure save data exists
    if (!SaveData)
    {
        return;
    }
    //Saves and applies the new volume
    SaveData->SFXVolume = Volume;
    SaveProgress();
    ApplyVolume();
}

float UMazeGameInstance::GetMasterVolume() const
{
    //Returns the saved master volume
    return SaveData ? SaveData->MasterVolume : 1.f;
}

float UMazeGameInstance::GetMusicVolume() const
{
    //Returns the saved music volume
    return SaveData ? SaveData->MusicVolume : 1.f;
}

float UMazeGameInstance::GetSFXVolume() const
{
    //Returns the saved sound effects volume
    return SaveData ? SaveData->SFXVolume : 1.f;
}

void UMazeGameInstance::ApplyVolume()
{
    //Makes sure the audio assets are set
    if (!VolumeMix || !MusicClass || !SFXClass || !SaveData)
    {
        return;
    }
    //Sets music and sound effects volume, both affected by master volume
    UGameplayStatics::SetSoundMixClassOverride(this, VolumeMix, MusicClass, SaveData->MasterVolume * SaveData->MusicVolume, 1.f, 0.f, true);
    UGameplayStatics::SetSoundMixClassOverride(this, VolumeMix, SFXClass, SaveData->MasterVolume * SaveData->SFXVolume, 1.f, 0.f, true);
    //Turns on the volume changes
    UGameplayStatics::PushSoundMixModifier(this, VolumeMix);
}
