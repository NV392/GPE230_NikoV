#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HeroCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UNiagaraSystem;

UCLASS()
class GPE230_NIKOV_API AHeroCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    //Hero constructor
    AHeroCharacter();
    //Binds movement and ability keys
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    //Adds health to the hero
    void Heal(float Amount);

protected:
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
    void ResetStun();

private:
    //Keeps the camera behind the character
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USpringArmComponent> SpringArm;
    //The camera
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UCameraComponent> ViewCamera;
    //Starting health amount
    UPROPERTY(EditAnywhere, Category = "Health")
    float Health = 50.f;
    //Max health
    UPROPERTY(EditAnywhere, Category = "Health")
    float MaxHealth = 100.f;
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
    //Variable that controls whether or not you can use the ability
    bool bCanStun = true;
    //Timer for ending the ability cooldown
    FTimerHandle StunCooldownTimer;
};
