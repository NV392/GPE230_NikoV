#include "HeroCharacter.h"

#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "Animation/AnimSequence.h"
#include "Sound/SoundBase.h"
#include "Engine/DamageEvents.h"
#include "Enemy.h"
#include "MazeGameInstance.h"
#include "MazeMenus.h"

AHeroCharacter::AHeroCharacter()
{
    //Makes sure only the camera rotates with your mouse
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;
    //Makes the character face their movement direction
    GetCharacterMovement()->bOrientRotationToMovement = true;
    //Attaches the spring arm to the capsule
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(GetRootComponent());
    //Camera distance
    SpringArm->TargetArmLength = 300.f;
    //Makes the camera orbit the character
    SpringArm->bUsePawnControlRotation = true;
    //Attaches the camera to the spring arm
    ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
    ViewCamera->SetupAttachment(SpringArm);
    //Sets the HUD and menus
    HUDWidgetClass = UHUDWidget::StaticClass();
    PauseMenuClass = UPauseMenuWidget::StaticClass();
    VictoryMenuClass = UVictoryWidget::StaticClass();
    GameOverMenuClass = UGameOverWidget::StaticClass();
}

void AHeroCharacter::BeginPlay()
{
    Super::BeginPlay();
    //Shows the HUD and hides the cursor
    if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0))
    {
        if (HUDWidgetClass)
        {
            CreateWidget<UUserWidget>(PlayerController, HUDWidgetClass)->AddToViewport();
        }
        PlayerController->SetInputMode(FInputModeGameOnly());
        PlayerController->bShowMouseCursor = false;
    }
    //Plays the gameplay music
    if (GameplayMusic)
    {
        UGameplayStatics::SpawnSound2D(this, GameplayMusic);
    }
    //Applies the saved volume
    if (UMazeGameInstance* GameInstance = GetGameInstance<UMazeGameInstance>())
    {
        GameInstance->ApplyVolume();
    }
}

void AHeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    //Binds axis mappings
    PlayerInputComponent->BindAxis(FName("MoveForward"), this, &AHeroCharacter::MoveForward);
    PlayerInputComponent->BindAxis(FName("MoveRight"), this, &AHeroCharacter::MoveRight);
    PlayerInputComponent->BindAxis(FName("Turn"), this, &AHeroCharacter::Turn);
    PlayerInputComponent->BindAxis(FName("LookUp"), this, &AHeroCharacter::LookUp);
    //Binds action mappings
    PlayerInputComponent->BindAction(FName("Stun"), IE_Pressed, this, &AHeroCharacter::Stun);
    PlayerInputComponent->BindAction(FName("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(FName("Pause"), IE_Pressed, this, &AHeroCharacter::PauseGame);
}

void AHeroCharacter::MoveForward(float Value)
{
    if (Controller && Value != 0.f)
    {
        //Camera yaw
        const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
        //Camera forward movement
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AHeroCharacter::MoveRight(float Value)
{
    if (Controller && Value != 0.f)
    {
        //Camera yaw
        const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
        //Camera right movement
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void AHeroCharacter::Turn(float Value)
{
    //Left/right camera rotation
    AddControllerYawInput(Value);
}

void AHeroCharacter::LookUp(float Value)
{
    //Up/down camera rotation
    AddControllerPitchInput(Value);
}

float AHeroCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    //Makes sure the hero can't take damage after dying
    if (bIsDead)
    {
        return 0.f;
    }
    //Gets the damage taken
    const float DamageTaken = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    //Removes health without going below 0
    Health = FMath::Max(Health - DamageTaken, 0.f);
    //Kills the hero when they run out of health
    if (Health <= 0.f)
    {
        Die();
    }
    return DamageTaken;
}

void AHeroCharacter::Heal(float Amount)
{
    //Adds health without going above its maximum
    Health = FMath::Min(Health + Amount, MaxHealth);
}

float AHeroCharacter::GetHealthPercent() const
{
    //Turns health into a percent
    return Health / MaxHealth;
}

float AHeroCharacter::GetStunCooldownPercent() const
{
    //Gets the time left on the cooldown
    const float TimeRemaining = GetWorldTimerManager().GetTimerRemaining(StunCooldownTimer);
    return TimeRemaining > 0.f ? TimeRemaining / StunCooldown : 0.f;
}

void AHeroCharacter::Stun()
{
    //Makes sure the player can't use the stun while its on cooldown
    if (!bCanStun)
    {
        return;
    }
    //Disables the ability to use the stun
    bCanStun = false;
    //Spawns a particle effect and plays a sound to show the stun
    if (StunEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), StunEffect, GetActorLocation());
    }
    if (StunSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, StunSound, GetActorLocation());
    }
    //Gets every enemy
    TArray<AActor*> Enemies;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AEnemy::StaticClass(), Enemies);
    //Applies the stun to every enemy within the stun's range
    for (AActor* Actor : Enemies)
    {
        if (FVector::Dist(GetActorLocation(), Actor->GetActorLocation()) <= StunRadius)
        {
            if (AEnemy* Enemy = Cast<AEnemy>(Actor))
            {
                Enemy->Stun(StunDuration);
            }
        }
    }
    //Makes the ability usable again after a cooldown ends
    GetWorldTimerManager().SetTimer(StunCooldownTimer, this, &AHeroCharacter::EndStunCooldown, StunCooldown);
}

void AHeroCharacter::EndStunCooldown()
{
    //Makes the ability usable again
    bCanStun = true;
}

void AHeroCharacter::ResetStunCooldown()
{
    //Ends the cooldown early
    GetWorldTimerManager().ClearTimer(StunCooldownTimer);
    EndStunCooldown();
}

void AHeroCharacter::AddKey(FName KeyID)
{
    //Stores the key
    CollectedKeys.Add(KeyID);
}

bool AHeroCharacter::HasKey(FName KeyID) const
{
    //Checks for the key
    return CollectedKeys.Contains(KeyID);
}

void AHeroCharacter::PauseGame()
{
    //Makes sure you can't pause after dying
    if (bIsDead)
    {
        return;
    }
    if (UMazeGameInstance* GameInstance = GetGameInstance<UMazeGameInstance>())
    {
        GameInstance->ShowMenu(PauseMenuClass);
    }
}

void AHeroCharacter::Win()
{
    //Saves progress and shows the victory screen
    if (UMazeGameInstance* GameInstance = GetGameInstance<UMazeGameInstance>())
    {
        GameInstance->CompleteCurrentLevel();
        GameInstance->ShowMenu(VictoryMenuClass);
    }
}

void AHeroCharacter::Die()
{
    //Marks the hero as dead
    bIsDead = true;
    //Stops the hero from moving
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        DisableInput(PlayerController);
    }
    GetCharacterMovement()->DisableMovement();
    //Plays the death animation
    float DeathDelay = 0.1f;
    if (DeathAnimation)
    {
        GetMesh()->PlayAnimation(DeathAnimation, false);
        DeathDelay = DeathAnimation->GetPlayLength();
    }
    //Shows the game over screen
    GetWorldTimerManager().SetTimer(DeathTimer, this, &AHeroCharacter::ShowGameOver, DeathDelay);
}

void AHeroCharacter::ShowGameOver()
{
    //Opens the game over screen
    if (UMazeGameInstance* GameInstance = GetGameInstance<UMazeGameInstance>())
    {
        GameInstance->ShowMenu(GameOverMenuClass);
    }
}
