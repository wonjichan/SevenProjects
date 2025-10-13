#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Pawn_Dron.generated.h"

class UArrowComponent; 
class USpringArmComponent; 
class UCameraComponent; 
struct FInputActionValue; 

UCLASS()
class MYPROJECT_API APawn_Dron : public APawn
{
	GENERATED_BODY()

public:
	APawn_Dron();

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Scene"); 
	USceneComponent* RootScene; 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Scene/Mesh");
	UStaticMeshComponent* StaticMeshComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Scene/Arrow");
	UArrowComponent* ArrowComp; 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera");
	USpringArmComponent* SpringArmComp; 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera");
	UCameraComponent* CameraComp; 

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void DronMove(const FInputActionValue& value); 
	void DronLook(const FInputActionValue& value);
	
	UPROPERTY(EditAnywhere, Category = "Properties"); 
	float MoveSpeed; 
};
