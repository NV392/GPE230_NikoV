#include "Door.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "HeroCharacter.h"

ADoor::ADoor()
{
    //Disables tick
    PrimaryActorTick.bCanEverTick = false;
    //Makes the door's root
    DoorRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DoorRoot"));
    SetRootComponent(DoorRoot);
    //Attaches the door's mesh visual
    DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
    DoorMesh->SetupAttachment(GetRootComponent());
    //Gives the door a cube mesh
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        DoorMesh->SetStaticMesh(CubeMesh.Object);
        DoorMesh->SetRelativeScale3D(FVector(4.f, 4.f, 3.f));
        DoorMesh->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
    }
    //Makes a box that checks for the player
    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
    Trigger->SetupAttachment(GetRootComponent());
    Trigger->SetBoxExtent(FVector(300.f, 300.f, 150.f));
    Trigger->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
    Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

void ADoor::BeginPlay()
{
    Super::BeginPlay();
    //Detects overlapping
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &ADoor::OnTriggerOverlap);
}

void ADoor::OnTriggerOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    //Makes sure the door only opens once, for a player with the key
    AHeroCharacter* Hero = Cast<AHeroCharacter>(OtherActor);
    if (bIsOpen || !Hero || !Hero->HasKey(KeyID))
    {
        return;
    }
    bIsOpen = true;
    //Opens the door
    DoorMesh->AddWorldOffset(FVector(0.f, 0.f, OpenHeight));
    //Plays the door sound
    if (OpenSound)
    {
        UGameplayStatics::PlaySound2D(this, OpenSound);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Sound: %s has no Open Sound set"), *GetClass()->GetName());
    }
}
