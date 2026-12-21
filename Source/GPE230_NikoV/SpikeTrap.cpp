#include "SpikeTrap.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "HeroCharacter.h"

ASpikeTrap::ASpikeTrap()
{
    //Disables tick
    PrimaryActorTick.bCanEverTick = false;
    //Makes a box that can overlap the character
    Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
    SetRootComponent(Box);
    Box->SetBoxExtent(FVector(100.f, 100.f, 30.f));
    Box->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    //Attaches the trap's mesh visual
    TrapMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrapMesh"));
    TrapMesh->SetupAttachment(GetRootComponent());
    TrapMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    //Gives the trap a flat cylinder mesh
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (CylinderMesh.Succeeded())
    {
        TrapMesh->SetStaticMesh(CylinderMesh.Object);
        TrapMesh->SetRelativeScale3D(FVector(1.8f, 1.8f, 0.1f));
    }
}

void ASpikeTrap::BeginPlay()
{
    Super::BeginPlay();
    //Makes the trap red
    if (UMaterialInstanceDynamic* Material = TrapMesh->CreateAndSetMaterialInstanceDynamic(0))
    {
        Material->SetVectorParameterValue(FName("Color"), FLinearColor::Red);
    }
    //Detects overlapping
    Box->OnComponentBeginOverlap.AddDynamic(this, &ASpikeTrap::OnBoxOverlap);
}

void ASpikeTrap::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    //Makes sure only the player gets hurt
    if (AHeroCharacter* Hero = Cast<AHeroCharacter>(OtherActor))
    {
        UGameplayStatics::ApplyDamage(Hero, Damage, nullptr, this, UDamageType::StaticClass());
        //Plays the trap sound
        if (TrapSound)
        {
            UGameplayStatics::PlaySound2D(this, TrapSound);
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Sound: %s has no Trap Sound set"), *GetClass()->GetName());
        }
    }
}
