#include "MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "EngineUtils.h"
#include "MyPawn.h"
#include "Pawn_Dron.h"
#include "MyGameMode.h"
AMyPlayerController::AMyPlayerController() :
	MoveAction(nullptr), LookAction(nullptr), IMC(nullptr){
	IsToggle = false; 
}

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay(); 
	FActorSpawnParameters SpawnParams; 
	Dron = GetWorld()->SpawnActor<APawn_Dron>(APawn_Dron::StaticClass(), FVector(0, 0, 100), FRotator::ZeroRotator, SpawnParams);

	for (TActorIterator<AMyPawn> It(GetWorld()); It; ++It)
	{
		PawnCharacter = *It;
		break;
	}
	for (TActorIterator<APawn_Dron> It(GetWorld()); It; ++It)
	{
		Dron = *It;
		break;
	}

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Subsystem->RemoveMappingContext(IMC);
			Subsystem->RemoveMappingContext(DronIMC);
			if (IsToggle)
			{
				if (DronIMC)
				{
					Subsystem->AddMappingContext(DronIMC, 0);
				}
			}
			else
			{
				if (IMC)
				{
					Subsystem->AddMappingContext(IMC, 0);
				}
			}
			if (ToggleIMC)
			{
				Subsystem->AddMappingContext(ToggleIMC, 1);
			}
		}
	}
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (this)
		{
			if (this->ToggleAction)
			{
				EnhancedInput->BindAction(
					this->ToggleAction,
					ETriggerEvent::Triggered,
					this,
					&AMyPlayerController::TogglePawn
				);
			}
		}
	}
}

void AMyPlayerController::TogglePawn(const FInputActionValue& value)
{
	bool ToggleValue = value.Get<bool>();

	if (!ToggleValue) return; 

	//IsToggle = Possess Pawn이 바뀌면 true, 아니면 false 
	//IsToggle이 true인 상태 == 이미 Possess(Dron)이 된 상태 
	if (Dron && PawnCharacter)
	{
		if (IsToggle)
		{
			this->Possess(Cast<APawn>(PawnCharacter));
			UE_LOG(LogTemp, Warning, TEXT("1Pawn Name: %s"), *GetNameSafe(PawnCharacter));
			IsToggle = false;
		}
		//IsToggle이 false일 떄 == Possess(Dron)을 할 수 있는 상태 
		else
		{
			this->Possess(Cast<APawn>(Dron));
			UE_LOG(LogTemp, Warning, TEXT("2Pawn Name: %s"), *GetNameSafe(Dron));
			IsToggle = true;
		}
	}
}
