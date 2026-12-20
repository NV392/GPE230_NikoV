#include "Pickup.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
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
}

void APickup::BeginPlay()
{
    Super::BeginPlay();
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
        //Deletes the pickup
        Destroy();
    }
}
