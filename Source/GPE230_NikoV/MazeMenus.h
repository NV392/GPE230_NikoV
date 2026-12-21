#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MazeMenus.generated.h"

class UVerticalBox;
class UButton;
class USlider;
class UProgressBar;
class UMazeGameInstance;

UCLASS(Abstract)
class GPE230_NIKOV_API UMazeMenuWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    //Makes the menu background and title
    UVerticalBox* BuildPanel(const FString& Title);
    //Adds text to the menu
    void AddText(UVerticalBox* Box, const FString& Text, int32 FontSize);
    //Adds a button that makes a click sound
    UButton* AddButton(UVerticalBox* Box, const FString& Label);
    //Adds a labeled volume slider
    USlider* AddSlider(UVerticalBox* Box, const FString& Label, float StartValue);
    //Switches to another menu
    void SwitchToMenu(TSubclassOf<UUserWidget> MenuClass);
    //Gets the game instance
    UMazeGameInstance* GetMazeGameInstance() const;
    //Buttons used by multiple menus
    UFUNCTION()
    void PlayClickSound();
    UFUNCTION()
    void OnMainMenuClicked();
    UFUNCTION()
    void OnQuitClicked();
};

UCLASS()
class GPE230_NIKOV_API UMainMenuWidget : public UMazeMenuWidget
{
    GENERATED_BODY()

protected:
    //Builds the menu
    virtual void NativeOnInitialized() override;

private:
    UFUNCTION()
    void OnStartClicked();
    UFUNCTION()
    void OnLevelSelectClicked();
    UFUNCTION()
    void OnOptionsClicked();
};

UCLASS()
class GPE230_NIKOV_API ULevelSelectWidget : public UMazeMenuWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeOnInitialized() override;

private:
    //Adds a level button that only works if the level is unlocked
    UButton* AddLevelButton(UVerticalBox* Box, int32 LevelNumber);
    UFUNCTION()
    void OnLevel1Clicked();
    UFUNCTION()
    void OnLevel2Clicked();
    UFUNCTION()
    void OnLevel3Clicked();
    UFUNCTION()
    void OnBackClicked();
};

UCLASS()
class GPE230_NIKOV_API UOptionsWidget : public UMazeMenuWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeOnInitialized() override;

private:
    UFUNCTION()
    void OnMasterChanged(float Value);
    UFUNCTION()
    void OnMusicChanged(float Value);
    UFUNCTION()
    void OnSFXChanged(float Value);
    UFUNCTION()
    void OnBackClicked();
};

UCLASS()
class GPE230_NIKOV_API UPauseMenuWidget : public UMazeMenuWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeOnInitialized() override;

private:
    UFUNCTION()
    void OnResumeClicked();
};

UCLASS()
class GPE230_NIKOV_API UVictoryWidget : public UMazeMenuWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeOnInitialized() override;

private:
    UFUNCTION()
    void OnNextLevelClicked();
};

UCLASS()
class GPE230_NIKOV_API UGameOverWidget : public UMazeMenuWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeOnInitialized() override;

private:
    UFUNCTION()
    void OnRestartClicked();
};

UCLASS()
class GPE230_NIKOV_API UHUDWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    //Builds the HUD
    virtual void NativeOnInitialized() override;
    //Updates the bars every frame
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    //Adds a labeled bar to the HUD
    UProgressBar* AddBar(UVerticalBox* Box, const FString& Label, FLinearColor Color);
    //Health bar
    UPROPERTY()
    TObjectPtr<UProgressBar> HealthBar;
    //Stun cooldown bar
    UPROPERTY()
    TObjectPtr<UProgressBar> StunBar;
};
