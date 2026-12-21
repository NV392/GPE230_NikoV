#include "Pickup.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "HeroCharacter.h"

APickup::APickup()
{
    //Disables tick
    PrimaryActorTick.bCanEverTick = false;
    //Makes a sphere that can overlap the character
    Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
    SetRootComponent(Sphere);
    Sphere->SetSphereRadius(50.f);
    Sphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    //Attaches the pickup's mesh visual
    PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
    PickupMesh->SetupAttachment(GetRootComponent());
    PickupMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    //Gives the pickup a sphere mesh
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereMesh.Succeeded())
    {
        PickupMesh->SetStaticMesh(SphereMesh.Object);
        PickupMesh->SetRelativeScale3D(FVector(0.5f));
    }
}

void APickup::BeginPlay()
{
    Super::BeginPlay();
    //Gives the pickup its color
    if (UMaterialInstanceDynamic* Material = PickupMesh->CreateAndSetMaterialInstanceDynamic(0))
    {
        Material->SetVectorParameterValue(FName("Color"), PickupColor);
    }
    //Detects overlapping
    Sphere->OnComponentBeginOverlap.AddDynamic(this, &APickup::OnSphereOverlap);
}

void APickup::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    //Makes sure only the player can pick it up
    if (AHeroCharacter* Hero = Cast<AHeroCharacter>(OtherActor))
    {
        //Applies the given pickup's effects
        ApplyPickup(Hero);
        //Plays the pickup sound
        if (PickupSound)
        {
            UGameplayStatics::PlaySound2D(this, PickupSound);
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Sound: %s has no Pickup Sound set"), *GetClass()->GetName());
        }
        //Deletes the pickup
        Destroy();
    }
}
