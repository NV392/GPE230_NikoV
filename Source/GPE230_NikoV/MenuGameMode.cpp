#include "MenuGameMode.h"
#include "MazeMenus.h"
#include "MazeGameInstance.h"
#include "GameFramework/SpectatorPawn.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

AMenuGameMode::AMenuGameMode()
{
    //Uses an invisible pawn so nothing shows behind the menu
    DefaultPawnClass = ASpectatorPawn::StaticClass();
}

void AMenuGameMode::BeginPlay()
{
    Super::BeginPlay();
    //Shows the main menu
    if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0))
    {
        CreateWidget<UMainMenuWidget>(PlayerController, UMainMenuWidget::StaticClass())->AddToViewport();
        PlayerController->SetInputMode(FInputModeUIOnly());
        PlayerController->bShowMouseCursor = true;
    }
    //Plays the menu music and applies the saved volume
    if (UMazeGameInstance* GameInstance = GetGameInstance<UMazeGameInstance>())
    {
        if (GameInstance->MenuMusic)
        {
            UGameplayStatics::SpawnSound2D(this, GameInstance->MenuMusic);
        }
        GameInstance->ApplyVolume();
    }
}
