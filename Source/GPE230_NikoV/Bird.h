#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "Bird.generated.h"

class UCapsuleComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;

UCLASS()
class GPE230_NIKOV_API ABird : public APawn
{
    GENERATED_BODY()

public:
    //Constructor for setting up the bird
    ABird();
    //Movement input binding
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

protected:
    //Adds Enhanced Input mapping context upon game start
    virtual void BeginPlay() override;
    //Forwards/backwards Legacy movement
    void MoveForward(float Value);
    //Left/right Legacy rotation
    void Turn(float Value);
    //Up/down Legacy rotation
    void LookUp(float Value);
    //Forwards/backwards Enhanced Input movement
    void Move(const FInputActionValue& Value);
    //Enhanced Input rotation
    void Look(const FInputActionValue& Value);
    //Links keys to Input Actions
    UPROPERTY(EditAnywhere, Category = "Input")
    TObjectPtr<UInputMappingContext> BirdMappingContext;
    //Forwards/backwards Input action
    UPROPERTY(EditAnywhere, Category = "Input")
    TObjectPtr<UInputAction> MoveAction;
    //Rotation Input Action
    UPROPERTY(EditAnywhere, Category = "Input")
    TObjectPtr<UInputAction> LookAction;
    //Toggles between Enhanced Input/Legacy
    UPROPERTY(EditAnywhere, Category = "Input")
    bool bUseEnhancedInput = true;

private:
    //Allows the bird to collide with the map
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UCapsuleComponent> Capsule;
    //The bird's skeletal mesh visual
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USkeletalMeshComponent> BirdMesh;
    //Keeps the camera behind the bird
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USpringArmComponent> SpringArm;
    //The player's camera view
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UCameraComponent> ViewCamera;
};
