#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

class UInputAction;
class UInputMappingContext;
class APawn_Dron; 
class AMyPawn;

UCLASS()
class MYPROJECT_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AMyPlayerController(); 
	virtual void BeginPlay() override; 

	UPROPERTY(EditDefaultsOnly, Category = "Inputs")
	UInputAction* MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Inputs")
	UInputAction* LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Inputs/Mapping")
	UInputMappingContext* IMC;

	UPROPERTY(EditDefaultsOnly, Category = "Dron/Inputs")
	UInputAction* DronMoveAction; 

	UPROPERTY(EditDefaultsOnly, Category = "Dron/Inputs")
	UInputAction* DronLookAction; 
	
	UPROPERTY(EditDefaultsOnly, Category = "Dron/Inputs/Mapping") 
	UInputMappingContext* DronIMC; 
	
	UPROPERTY(EditDefaultsOnly, Category = "Toggle/Inputs")
	UInputAction* ToggleAction; 

	UPROPERTY(EditDefaultsOnly, Category = "Toggle/Inputs/Mapping")
	UInputMappingContext* ToggleIMC; 

	UPROPERTY(VisibleAnywhere, Category= "PawnClass")
	AMyPawn* PawnCharacter;
	UPROPERTY(VisibleAnywhere, Category = "PawnClass")
	APawn_Dron* Dron;

	UFUNCTION()
	void TogglePawn(const FInputActionValue& value);

	UPROPERTY();
	bool IsToggle; 
};
