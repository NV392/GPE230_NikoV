#include "MazeMenus.h"
#include "MazeGameInstance.h"
#include "HeroCharacter.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/Border.h"
#include "Components/SizeBox.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/Slider.h"
#include "Components/ProgressBar.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

//Makes text with a set font size
static UTextBlock* MakeText(UWidgetTree* Tree, const FString& Text, int32 FontSize)
{
    //Makes the text and sets its font size
    UTextBlock* TextBlock = Tree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    TextBlock->SetText(FText::FromString(Text));
    FSlateFontInfo FontInfo = TextBlock->GetFont();
    FontInfo.Size = FontSize;
    TextBlock->SetFont(FontInfo);
    return TextBlock;
}

//Base menu helpers

UVerticalBox* UMazeMenuWidget::BuildPanel(const FString& Title)
{
    //Makes the menu's root
    UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
    WidgetTree->RootWidget = Root;
    //Makes a dark background in the middle of the screen
    UBorder* Panel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
    Panel->SetBrushColor(FLinearColor(0.f, 0.f, 0.f, 0.75f));
    Panel->SetPadding(FMargin(40.f));
    UOverlaySlot* PanelSlot = Root->AddChildToOverlay(Panel);
    PanelSlot->SetHorizontalAlignment(HAlign_Center);
    PanelSlot->SetVerticalAlignment(VAlign_Center);
    //Sets the menu width
    USizeBox* SizeBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
    SizeBox->SetMinDesiredWidth(400.f);
    Panel->SetContent(SizeBox);
    //Holds the title and buttons
    UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    SizeBox->SetContent(Box);
    AddText(Box, Title, 36);
    return Box;
}

void UMazeMenuWidget::AddText(UVerticalBox* Box, const FString& Text, int32 FontSize)
{
    //Centers the text
    UVerticalBoxSlot* TextSlot = Box->AddChildToVerticalBox(MakeText(WidgetTree, Text, FontSize));
    TextSlot->SetHorizontalAlignment(HAlign_Center);
    TextSlot->SetPadding(FMargin(0.f, 0.f, 0.f, 20.f));
}

UButton* UMazeMenuWidget::AddButton(UVerticalBox* Box, const FString& Label)
{
    //Makes a button with text on it
    UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
    UTextBlock* ButtonText = MakeText(WidgetTree, Label, 22);
    ButtonText->SetColorAndOpacity(FSlateColor(FLinearColor::Black));
    Button->SetContent(ButtonText);
    UVerticalBoxSlot* ButtonSlot = Box->AddChildToVerticalBox(Button);
    ButtonSlot->SetHorizontalAlignment(HAlign_Fill);
    ButtonSlot->SetPadding(FMargin(0.f, 6.f));
    //Makes the button play a click sound
    Button->OnPressed.AddDynamic(this, &UMazeMenuWidget::PlayClickSound);
    return Button;
}

USlider* UMazeMenuWidget::AddSlider(UVerticalBox* Box, const FString& Label, float StartValue)
{
    //Puts the label next to the slider
    UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass());
    UHorizontalBoxSlot* LabelSlot = Row->AddChildToHorizontalBox(MakeText(WidgetTree, Label, 20));
    LabelSlot->SetVerticalAlignment(VAlign_Center);
    LabelSlot->SetPadding(FMargin(0.f, 0.f, 20.f, 0.f));
    //Makes the slider
    USizeBox* SliderSize = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
    SliderSize->SetWidthOverride(250.f);
    USlider* Slider = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass());
    Slider->SetValue(StartValue);
    SliderSize->SetContent(Slider);
    UHorizontalBoxSlot* SliderSlot = Row->AddChildToHorizontalBox(SliderSize);
    SliderSlot->SetVerticalAlignment(VAlign_Center);
    UVerticalBoxSlot* RowSlot = Box->AddChildToVerticalBox(Row);
    RowSlot->SetHorizontalAlignment(HAlign_Right);
    RowSlot->SetPadding(FMargin(0.f, 8.f));
    return Slider;
}

void UMazeMenuWidget::SwitchToMenu(TSubclassOf<UUserWidget> MenuClass)
{
    //Opens the new menu and removes the old one
    if (APlayerController* PlayerController = GetOwningPlayer())
    {
        if (UUserWidget* Menu = CreateWidget<UUserWidget>(PlayerController, MenuClass))
        {
            Menu->AddToViewport();
        }
    }
    RemoveFromParent();
}

UMazeGameInstance* UMazeMenuWidget::GetMazeGameInstance() const
{
    //Returns the game instance
    return Cast<UMazeGameInstance>(GetGameInstance());
}

void UMazeMenuWidget::PlayClickSound()
{
    //Plays the click sound, even while paused
    UMazeGameInstance* GameInstance = GetMazeGameInstance();
    if (GameInstance && GameInstance->ClickSound)
    {
        UGameplayStatics::PlaySound2D(this, GameInstance->ClickSound);
    }
}

void UMazeMenuWidget::OnMainMenuClicked()
{
    //Opens the main menu
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->OpenMainMenu();
    }
}

void UMazeMenuWidget::OnQuitClicked()
{
    //Quits the game
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->QuitGame();
    }
}

//Main menu

void UMainMenuWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    UVerticalBox* Box = BuildPanel(TEXT("Maze Escape"));
    AddButton(Box, TEXT("Start Game"))->OnClicked.AddDynamic(this, &UMainMenuWidget::OnStartClicked);
    AddButton(Box, TEXT("Level Select"))->OnClicked.AddDynamic(this, &UMainMenuWidget::OnLevelSelectClicked);
    AddButton(Box, TEXT("Options"))->OnClicked.AddDynamic(this, &UMainMenuWidget::OnOptionsClicked);
    AddButton(Box, TEXT("Quit"))->OnClicked.AddDynamic(this, &UMainMenuWidget::OnQuitClicked);
}

void UMainMenuWidget::OnStartClicked()
{
    //Starts level 1
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->OpenLevelByNumber(1);
    }
}

void UMainMenuWidget::OnLevelSelectClicked()
{
    //Opens the level select menu
    SwitchToMenu(ULevelSelectWidget::StaticClass());
}

void UMainMenuWidget::OnOptionsClicked()
{
    //Opens the options menu
    SwitchToMenu(UOptionsWidget::StaticClass());
}

//Level select

void ULevelSelectWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    UVerticalBox* Box = BuildPanel(TEXT("Level Select"));
    AddLevelButton(Box, 1)->OnClicked.AddDynamic(this, &ULevelSelectWidget::OnLevel1Clicked);
    AddLevelButton(Box, 2)->OnClicked.AddDynamic(this, &ULevelSelectWidget::OnLevel2Clicked);
    AddLevelButton(Box, 3)->OnClicked.AddDynamic(this, &ULevelSelectWidget::OnLevel3Clicked);
    AddButton(Box, TEXT("Back"))->OnClicked.AddDynamic(this, &ULevelSelectWidget::OnBackClicked);
}

UButton* ULevelSelectWidget::AddLevelButton(UVerticalBox* Box, int32 LevelNumber)
{
    //Checks if the level is unlocked
    UMazeGameInstance* GameInstance = GetMazeGameInstance();
    const bool bUnlocked = GameInstance && GameInstance->IsLevelUnlocked(LevelNumber);
    //Locks the button if the level isn't unlocked
    const FString Label = FString::Printf(TEXT("Level %d%s"), LevelNumber, bUnlocked ? TEXT("") : TEXT(" (Locked)"));
    UButton* Button = AddButton(Box, Label);
    Button->SetIsEnabled(bUnlocked);
    return Button;
}

void ULevelSelectWidget::OnLevel1Clicked()
{
    //Opens level 1
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->OpenLevelByNumber(1);
    }
}

void ULevelSelectWidget::OnLevel2Clicked()
{
    //Opens level 2
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->OpenLevelByNumber(2);
    }
}

void ULevelSelectWidget::OnLevel3Clicked()
{
    //Opens level 3
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->OpenLevelByNumber(3);
    }
}

void ULevelSelectWidget::OnBackClicked()
{
    //Goes back to the main menu
    SwitchToMenu(UMainMenuWidget::StaticClass());
}

//Options

void UOptionsWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    //Gets the saved volume
    UMazeGameInstance* GameInstance = GetMazeGameInstance();
    const float Master = GameInstance ? GameInstance->GetMasterVolume() : 1.f;
    const float Music = GameInstance ? GameInstance->GetMusicVolume() : 1.f;
    const float SFX = GameInstance ? GameInstance->GetSFXVolume() : 1.f;
    UVerticalBox* Box = BuildPanel(TEXT("Options"));
    AddSlider(Box, TEXT("Master Volume"), Master)->OnValueChanged.AddDynamic(this, &UOptionsWidget::OnMasterChanged);
    AddSlider(Box, TEXT("Music Volume"), Music)->OnValueChanged.AddDynamic(this, &UOptionsWidget::OnMusicChanged);
    AddSlider(Box, TEXT("Sound Effects Volume"), SFX)->OnValueChanged.AddDynamic(this, &UOptionsWidget::OnSFXChanged);
    AddButton(Box, TEXT("Back"))->OnClicked.AddDynamic(this, &UOptionsWidget::OnBackClicked);
}

void UOptionsWidget::OnMasterChanged(float Value)
{
    //Saves the new volume
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->SetMasterVolume(Value);
    }
}

void UOptionsWidget::OnMusicChanged(float Value)
{
    //Saves the new music volume
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->SetMusicVolume(Value);
    }
}

void UOptionsWidget::OnSFXChanged(float Value)
{
    //Saves the new sound effects volume
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->SetSFXVolume(Value);
    }
}

void UOptionsWidget::OnBackClicked()
{
    //Goes back to the main menu
    SwitchToMenu(UMainMenuWidget::StaticClass());
}

//Pause menu

void UPauseMenuWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    UVerticalBox* Box = BuildPanel(TEXT("Paused"));
    AddButton(Box, TEXT("Resume"))->OnClicked.AddDynamic(this, &UPauseMenuWidget::OnResumeClicked);
    AddButton(Box, TEXT("Main Menu"))->OnClicked.AddDynamic(this, &UPauseMenuWidget::OnMainMenuClicked);
    AddButton(Box, TEXT("Quit"))->OnClicked.AddDynamic(this, &UPauseMenuWidget::OnQuitClicked);
}

void UPauseMenuWidget::OnResumeClicked()
{
    //Closes the menu and unpauses
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->ResumeGame(this);
    }
}

//Victory screen

void UVictoryWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    UVerticalBox* Box = BuildPanel(TEXT("You Escaped!"));
    AddButton(Box, TEXT("Next Level"))->OnClicked.AddDynamic(this, &UVictoryWidget::OnNextLevelClicked);
    AddButton(Box, TEXT("Main Menu"))->OnClicked.AddDynamic(this, &UVictoryWidget::OnMainMenuClicked);
}

void UVictoryWidget::OnNextLevelClicked()
{
    //Opens the next level
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->OpenNextLevel();
    }
}

//Game over screen

void UGameOverWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    UVerticalBox* Box = BuildPanel(TEXT("Game Over"));
    AddButton(Box, TEXT("Restart Level"))->OnClicked.AddDynamic(this, &UGameOverWidget::OnRestartClicked);
    AddButton(Box, TEXT("Main Menu"))->OnClicked.AddDynamic(this, &UGameOverWidget::OnMainMenuClicked);
}

void UGameOverWidget::OnRestartClicked()
{
    //Restarts the level
    if (UMazeGameInstance* GameInstance = GetMazeGameInstance())
    {
        GameInstance->RestartLevel();
    }
}

//HUD

void UHUDWidget::NativeOnInitialized()
{
    Super::NativeOnInitialized();
    //Makes the HUD's root
    UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass());
    WidgetTree->RootWidget = Root;
    //Puts the bars in the top-left corner
    UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
    UOverlaySlot* BoxSlot = Root->AddChildToOverlay(Box);
    BoxSlot->SetHorizontalAlignment(HAlign_Left);
    BoxSlot->SetVerticalAlignment(VAlign_Top);
    BoxSlot->SetPadding(FMargin(30.f));
    HealthBar = AddBar(Box, TEXT("Health"), FLinearColor::Green);
    StunBar = AddBar(Box, TEXT("Stun Cooldown"), FLinearColor(0.2f, 0.5f, 1.f));
    //Makes sure the HUD doesn't block clicks
    SetVisibility(ESlateVisibility::HitTestInvisible);
}

UProgressBar* UHUDWidget::AddBar(UVerticalBox* Box, const FString& Label, FLinearColor Color)
{
    //The bar's label
    Box->AddChildToVerticalBox(MakeText(WidgetTree, Label, 18));
    //Makes the bar and sets its size and color
    USizeBox* BarSize = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
    BarSize->SetWidthOverride(300.f);
    BarSize->SetHeightOverride(25.f);
    UProgressBar* Bar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass());
    Bar->SetFillColorAndOpacity(Color);
    Bar->SetPercent(0.f);
    BarSize->SetContent(Bar);
    UVerticalBoxSlot* BarSlot = Box->AddChildToVerticalBox(BarSize);
    BarSlot->SetPadding(FMargin(0.f, 4.f, 0.f, 12.f));
    return Bar;
}

void UHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    //Updates the bars
    AHeroCharacter* Hero = Cast<AHeroCharacter>(GetOwningPlayerPawn());
    if (Hero && HealthBar && StunBar)
    {
        HealthBar->SetPercent(Hero->GetHealthPercent());
        StunBar->SetPercent(Hero->GetStunCooldownPercent());
    }
}
