#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HeroCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UNiagaraSystem;
class UUserWidget;
class USoundBase;
class UAnimSequence;

UCLASS()
class GPE230_NIKOV_API AHeroCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    //Hero constructor
    AHeroCharacter();
    //Binds movement and ability keys
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    //Takes away health when the hero gets hit
    virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
    //Adds health to the hero
    void Heal(float Amount);
    //Resets the stun cooldown
    void ResetStunCooldown();
    //Gives the hero a key
    void AddKey(FName KeyID);
    //Checks if the hero has a key
    bool HasKey(FName KeyID) const;
    //Wins the level
    void Win();
    //Whether or not the hero is dead
    bool IsDead() const { return bIsDead; }
    //Gets health for the HUD
    UFUNCTION(BlueprintPure, Category = "HUD")
    float GetHealthPercent() const;
    //Gets the stun cooldown for the HUD
    UFUNCTION(BlueprintPure, Category = "HUD")
    float GetStunCooldownPercent() const;

protected:
    //Activates when the game starts
    virtual void BeginPlay() override;
    //Forward/backwards movement
    void MoveForward(float Value);
    //Left/right movement
    void MoveRight(float Value);
    //Left/right camera turning
    void Turn(float Value);
    //Up/down camera turning
    void LookUp(float Value);
    //Stun ability
    void Stun();
    //Stun ability cooldown reset
    void EndStunCooldown();
    //Pause menu
    void PauseGame();
    //Kills the hero
    void Die();
    //Shows the game over screen
    void ShowGameOver();

private:
    //Keeps the camera behind the character
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USpringArmComponent> SpringArm;
    //The camera
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UCameraComponent> ViewCamera;
    //Starting health amount
    UPROPERTY(EditAnywhere, Category = "Health")
    float Health = 100.f;
    //Max health
    UPROPERTY(EditAnywhere, Category = "Health")
    float MaxHealth = 100.f;
    //The death animation
    UPROPERTY(EditDefaultsOnly, Category = "Health")
    TObjectPtr<UAnimSequence> DeathAnimation;
    //Stun range
    UPROPERTY(EditAnywhere, Category = "Stun")
    float StunRadius = 500.f;
    //Stun duration
    UPROPERTY(EditAnywhere, Category = "Stun")
    float StunDuration = 2.f;
    //Stun cooldown
    UPROPERTY(EditAnywhere, Category = "Stun")
    float StunCooldown = 3.f;
    //Ability particle effect
    UPROPERTY(EditAnywhere, Category = "Stun")
    TObjectPtr<UNiagaraSystem> StunEffect;
    //Stun sound
    UPROPERTY(EditDefaultsOnly, Category = "Stun")
    TObjectPtr<USoundBase> StunSound;
    //Gameplay music
    UPROPERTY(EditDefaultsOnly, Category = "Audio")
    TObjectPtr<USoundBase> GameplayMusic;
    //The HUD and menus
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UUserWidget> HUDWidgetClass;
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UUserWidget> PauseMenuClass;
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UUserWidget> VictoryMenuClass;
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UUserWidget> GameOverMenuClass;
    //Variable that controls whether or not you can use the ability
    bool bCanStun = true;
    //Variable that makes it clear whether or not the hero is dead
    bool bIsDead = false;
    //Every key the player has
    TSet<FName> CollectedKeys;
    //Timer for ending the ability cooldown
    FTimerHandle StunCooldownTimer;
    //Timer for showing the game over screen
    FTimerHandle DeathTimer;
};
