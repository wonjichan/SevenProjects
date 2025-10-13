#include "Pawn_Dron.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/ArrowComponent.h"
#include "MyPlayerController.h" 
#include "EnhancedInputComponent.h"
APawn_Dron::APawn_Dron()
{
	PrimaryActorTick.bCanEverTick = false;
	
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(RootScene); 

	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh")); 
	StaticMeshComp->SetupAttachment(RootScene); 
	StaticMeshComp->SetRelativeLocationAndRotation(FVector(0.f, 0.f, -0.f), FRotator(0.f, -90.f, 0.f)); 

	ArrowComp = CreateDefaultSubobject<UArrowComponent>(TEXT("Arrow")); 
	ArrowComp->SetupAttachment(RootScene);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm")); 
	SpringArmComp->SetupAttachment(RootScene); 
	SpringArmComp->TargetArmLength = 300.0f; 
	SpringArmComp->bUsePawnControlRotation = true; 

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera")); 
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName); 
	CameraComp->bUsePawnControlRotation = false; 

	MoveSpeed = 50.0f; 
}

void APawn_Dron::BeginPlay()
{
	Super::BeginPlay();
	
}

void APawn_Dron::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APawn_Dron::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AMyPlayerController* PlayerController = Cast<AMyPlayerController>(GetController()))
		{
			if (PlayerController->DronMoveAction)
			{
				UE_LOG(LogTemp, Warning, TEXT("Before Dron Move Binding Function"));
				EnhancedInput->BindAction(
					PlayerController->DronMoveAction,
					ETriggerEvent::Triggered,
					this,
					&APawn_Dron::DronMove
				); 
				UE_LOG(LogTemp, Warning, TEXT("After Dron Move Binding Function"));
			}
			if (PlayerController->DronLookAction)
			{
				EnhancedInput->BindAction(
					PlayerController->DronLookAction,
					ETriggerEvent::Triggered,
					this,
					&APawn_Dron::DronLook
				);
			}
		}
	}
}

void APawn_Dron::DronMove(const FInputActionValue& value)
{
	UE_LOG(LogTemp, Warning, TEXT("Dron Moving Binding Function"));
	if (!Controller) return;  
	FVector MoveInput = value.Get<FVector>(); 
	
	float DeltaTime = GetWorld()->DeltaTimeSeconds;
	UE_LOG(LogTemp, Warning, TEXT("Dron before Dron Moving Logic")); 
	FVector MoveXY = FVector(MoveInput.X, MoveInput.Y,MoveInput.Z) * MoveSpeed * DeltaTime; 
	AddActorLocalOffset(MoveXY); 
	UE_LOG(LogTemp, Warning, TEXT("Dron After Dron Moving Logic"));
}
void APawn_Dron::DronLook(const FInputActionValue& value)
{

}