#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MyPawn.generated.h"

class UCapsuleComponent; 
class USkeletalMeshComponent; 
class USpringArmComponent; 
class UCameraComponent; 
class UArrowComponent; 
struct FInputActionValue; 

UCLASS()
class MYPROJECT_API AMyPawn : public APawn
{
	GENERATED_BODY()

public:
	AMyPawn();

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category="Capsule")
	UCapsuleComponent* CapsuleRoot; 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Capsule/Components")
	USkeletalMeshComponent* SkeletalMeshComp; 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SpringArm")
	USpringArmComponent* SpringArmComp; 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SpringArm/Camera")
	UCameraComponent* CameraComp; 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Capsule/Components")
	UArrowComponent* ArrowComp; 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Properties");
	float MoveSpeed; 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Properties");
	float RotateSpeed;
public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Move(const FInputActionValue& value); 
	void Look(const FInputActionValue& value); 
};
