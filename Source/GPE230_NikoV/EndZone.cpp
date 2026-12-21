#include "EndZone.h"
#include "Components/BoxComponent.h"
#include "HeroCharacter.h"

AEndZone::AEndZone()
{
    //Disables tick
    PrimaryActorTick.bCanEverTick = false;
    //Makes a box that detects the player
    Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
    SetRootComponent(Box);
    Box->SetBoxExtent(FVector(150.f, 150.f, 100.f));
    Box->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

void AEndZone::BeginPlay()
{
    Super::BeginPlay();
    //Detects overlapping
    Box->OnComponentBeginOverlap.AddDynamic(this, &AEndZone::OnBoxOverlap);
}

void AEndZone::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    //Makes sure only the living player can win
    AHeroCharacter* Hero = Cast<AHeroCharacter>(OtherActor);
    if (Hero && !Hero->IsDead())
    {
        Hero->Win();
    }
}
