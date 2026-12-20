#pragma once
#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "HeroAnimInstance.generated.h"

class AHeroCharacter;
class UCharacterMovementComponent;

UCLASS()
class GPE230_NIKOV_API UHeroAnimInstance : public UAnimInstance
{
    GENERATED_BODY()

public:
    //Runs when the animation begins
    virtual void NativeInitializeAnimation() override;
    //Tracks ground speed and whether or not you are falling
    virtual void NativeUpdateAnimation(float DeltaTime) override;
    //The character being animated
    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    TObjectPtr<AHeroCharacter> HeroCharacter;
    //The character's movement component
    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    TObjectPtr<UCharacterMovementComponent> HeroMovement;
    //The character's horizontal speed
    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    float GroundSpeed = 0.f;
    //Whether or not the character is in the air
    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    bool bIsFalling = false;
};
