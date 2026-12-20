#include "HeroCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Enemy.h"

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
}

void AHeroCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    //Binds axis mappings
    PlayerInputComponent->BindAxis(FName("MoveForward"), this, &AHeroCharacter::MoveForward);
    PlayerInputComponent->BindAxis(FName("MoveRight"), this, &AHeroCharacter::MoveRight);
    PlayerInputComponent->BindAxis(FName("Turn"), this, &AHeroCharacter::Turn);
    PlayerInputComponent->BindAxis(FName("LookUp"), this, &AHeroCharacter::LookUp);
    //Binds stun action mapping
    PlayerInputComponent->BindAction(FName("Stun"), IE_Pressed, this, &AHeroCharacter::Stun);
    //Binds jump action mapping
    PlayerInputComponent->BindAction(FName("Jump"), IE_Pressed, this, &ACharacter::Jump);
}

void AHeroCharacter::MoveForward(float Value)
{
    if (Controller && Value != 0.f)
    {
        //Camera yaw
        const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
        //Camera forward
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        //Camera movement
        AddMovementInput(Direction, Value);
    }
}

void AHeroCharacter::MoveRight(float Value)
{
    if (Controller && Value != 0.f)
    {
        //Camera yaw
        const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
        //Camera right
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
        //Camera movement
        AddMovementInput(Direction, Value);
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

void AHeroCharacter::Heal(float Amount)
{
    //Adds health without going above its maximum
    Health = FMath::Min(Health + Amount, MaxHealth);
    //Displays current health onscreen using debug message
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, FString::Printf(TEXT("Health: %f / %f"), Health, MaxHealth));
    }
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
    //Spawns a particle effect to visualize the stun
    if (StunEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), StunEffect, GetActorLocation());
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
    GetWorldTimerManager().SetTimer(StunCooldownTimer, this, &AHeroCharacter::ResetStun, StunCooldown);
}

void AHeroCharacter::ResetStun()
{
    //Makes the ability usable again
    bCanStun = true;
}
