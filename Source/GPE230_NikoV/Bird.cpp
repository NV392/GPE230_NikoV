#include "Bird.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

ABird::ABird()
{
    //Creates the capsule as the bird's root
    Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
    SetRootComponent(Capsule);
    //Makes sure the bird is blocked by map elements
    Capsule->SetCollisionProfileName(TEXT("Pawn"));
    //Attaches the skeletal mesh to the bird
    BirdMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BirdMesh"));
    BirdMesh->SetupAttachment(GetRootComponent());
    //Attaches the spring arm to the bird
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(GetRootComponent());
    //Attaches the camera to the spring arm
    ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
    ViewCamera->SetupAttachment(SpringArm);
    //Lets the bird rotate with the player's mouse movements
    bUseControllerRotationYaw = true;
    bUseControllerRotationPitch = true;
}

void ABird::BeginPlay()
{
    Super::BeginPlay();
    //Adds mapping context for Enhanced Input
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(BirdMappingContext, 0);
        }
    }
}

void ABird::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    //Legacy setup
    PlayerInputComponent->BindAxis(FName("MoveForward"), this, &ABird::MoveForward);
    PlayerInputComponent->BindAxis(FName("Turn"), this, &ABird::Turn);
    PlayerInputComponent->BindAxis(FName("LookUp"), this, &ABird::LookUp);
    //Enhanced Input setup
    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABird::Move);
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABird::Look);
    }
}

void ABird::MoveForward(float Value)
{
    //Moves the bird forward/backwards based on keyboard input
    if (Controller && Value != 0.f)
    {
        AddMovementInput(GetActorForwardVector(), Value);
    }
}

void ABird::Turn(float Value)
{
    //Turns the bird left/right based on mouse input
    AddControllerYawInput(Value);
}

void ABird::LookUp(float Value)
{
    //Turns the bird up/down based on mouse input
    AddControllerPitchInput(Value);
}

void ABird::Move(const FInputActionValue& Value)
{
    //Tracks W and S inputs for forwards and backwards movement
    const float DirectionValue = Value.Get<float>();
    if (Controller && DirectionValue != 0.f)
    {
        AddMovementInput(GetActorForwardVector(), DirectionValue);
    }
}

void ABird::Look(const FInputActionValue& Value)
{
    //Tracks mouse movements for camera yaw and pitch
    const FVector2D LookAxisValue = Value.Get<FVector2D>();
    AddControllerYawInput(LookAxisValue.X);
    AddControllerPitchInput(LookAxisValue.Y);
}
