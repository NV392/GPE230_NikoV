#pragma once
#include "CoreMinimal.h"
#include "Pickup.h"
#include "KeyPickup.generated.h"

UCLASS()
class GPE230_NIKOV_API AKeyPickup : public APickup
{
    GENERATED_BODY()

public:
    //Pickup constructor
    AKeyPickup();

protected:
    //Override for this pickup so that it gives a key
    virtual void ApplyPickup(AHeroCharacter* Hero) override;

private:
    //The door this key opens
    UPROPERTY(EditAnywhere, Category = "Key")
    FName KeyID = FName(TEXT("Key1"));
};
